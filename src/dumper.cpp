#include <windows.h>
#include <tlhelp32.h>
#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <regex>
#include <filesystem>
#include <map>
#include <algorithm>

namespace fs = std::filesystem;

struct Account {
    std::string steamid;
    std::string username;
    std::string persona;
};

struct TokenInfo {
    std::string username;
    std::string persona;
    std::string token;
};

std::string GetRegString(HKEY hKeyParent, LPCSTR subKey, LPCSTR valueName) {
    HKEY hKey;
    char buffer[MAX_PATH];
    DWORD size = sizeof(buffer);
    if (RegOpenKeyExA(hKeyParent, subKey, 0, KEY_READ, &hKey) == ERROR_SUCCESS) {
        if (RegQueryValueExA(hKey, valueName, NULL, NULL, (LPBYTE)buffer, &size) == ERROR_SUCCESS) {
            RegCloseKey(hKey);
            return std::string(buffer);
        }
        RegCloseKey(hKey);
    }
    return "";
}

std::string FindSteamPath() {
    std::string path;
    path = GetRegString(HKEY_CURRENT_USER, "Software\\Valve\\Steam", "SteamPath");
    if (!path.empty() && fs::is_directory(path)) return path;
    path = GetRegString(HKEY_LOCAL_MACHINE, "SOFTWARE\\WOW6432Node\\Valve\\Steam", "InstallPath");
    if (!path.empty() && fs::is_directory(path)) return path;
    path = GetRegString(HKEY_LOCAL_MACHINE, "SOFTWARE\\Valve\\Steam", "InstallPath");
    if (!path.empty() && fs::is_directory(path)) return path;
    return "";
}

std::vector<Account> ParseLoginUsers(std::string steamPath) {
    std::vector<Account> accounts;
    std::string vdfPath = steamPath + "\\config\\loginusers.vdf";
    std::ifstream file(vdfPath);
    if (!file.is_open()) return accounts;
    std::string content((std::istreambuf_iterator<char>(file)), std::istreambuf_iterator<char>());
    std::regex blockRegex("\"(\\d{17})\"\\s*\\{([^}]+)\\}");
    auto blocks_begin = std::sregex_iterator(content.begin(), content.end(), blockRegex);
    auto blocks_end = std::sregex_iterator();
    for (std::sregex_iterator i = blocks_begin; i != blocks_end; ++i) {
        std::smatch match = *i;
        std::string steamid = match[1].str();
        std::string block = match[2].str();
        std::regex nameRegex("\"AccountName\"\\s+\"([^\"]+)\"");
        std::regex personaRegex("\"PersonaName\"\\s+\"([^\"]+)\"");
        std::smatch nameMatch, personaMatch;
        if (std::regex_search(block, nameMatch, nameRegex)) {
            Account acc;
            acc.steamid = steamid;
            acc.username = nameMatch[1].str();
            if (std::regex_search(block, personaMatch, personaRegex))
                acc.persona = personaMatch[1].str();
            else
                acc.persona = "?";
            accounts.push_back(acc);
        }
    }
    return accounts;
}

void KillProcessByName(const char* name) {
    HANDLE hSnap = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    if (hSnap == INVALID_HANDLE_VALUE) return;
    PROCESSENTRY32 pe;
    pe.dwSize = sizeof(pe);
    if (Process32First(hSnap, &pe)) {
        do {
            if (_stricmp(pe.szExeFile, name) == 0) {
                HANDLE hProc = OpenProcess(PROCESS_TERMINATE, FALSE, pe.th32ProcessID);
                if (hProc) {
                    TerminateProcess(hProc, 0);
                    CloseHandle(hProc);
                }
            }
        } while (Process32Next(hSnap, &pe));
    }
    CloseHandle(hSnap);
}

bool IsProcessRunning(const char* name) {
    HANDLE hSnap = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    if (hSnap == INVALID_HANDLE_VALUE) return false;
    PROCESSENTRY32 pe;
    pe.dwSize = sizeof(pe);
    bool running = false;
    if (Process32First(hSnap, &pe)) {
        do {
            if (_stricmp(pe.szExeFile, name) == 0) {
                running = true;
                break;
            }
        } while (Process32Next(hSnap, &pe));
    }
    CloseHandle(hSnap);
    return running;
}

void LaunchSteam(std::string steamExe, std::string username) {
    std::string cmd = "\"" + steamExe + "\" -silent -login " + username;
    STARTUPINFOA si = { sizeof(si) };
    PROCESS_INFORMATION pi;
    if (CreateProcessA(NULL, (LPSTR)cmd.c_str(), NULL, NULL, FALSE, 0, NULL, NULL, &si, &pi)) {
        CloseHandle(pi.hProcess);
        CloseHandle(pi.hThread);
    }
    int timeout = 30;
    while (timeout-- > 0 && !IsProcessRunning("steam.exe")) Sleep(1000);
    timeout = 30;
    while (timeout-- > 0 && !IsProcessRunning("steamwebhelper.exe")) Sleep(1000);
    Sleep(12000);
}

std::string Base64Decode(std::string in) {
    for (char &c : in) {
        if (c == '-') c = '+';
        if (c == '_') c = '/';
    }
    while (in.length() % 4 != 0) in += '=';
    std::string out;
    static std::vector<int> T(256, -1);
    static bool init = false;
    if (!init) {
        for (int i = 0; i < 64; i++) T["ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/"[i]] = i;
        init = true;
    }
    int val = 0, valb = -8;
    for (unsigned char c : in) {
        if (T[c] == -1) continue;
        val = (val << 6) + T[c];
        valb += 6;
        if (valb >= 0) {
            out.push_back(char((val >> valb) & 0xFF));
            valb -= 8;
        }
    }
    return out;
}

std::map<std::string, std::string> ScanMemoryForTokens() {
    std::map<std::string, std::string> tokens;
    HANDLE hSnap = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    DWORD pid = 0;
    PROCESSENTRY32 pe = { sizeof(pe) };
    if (Process32First(hSnap, &pe)) {
        do {
            if (_stricmp(pe.szExeFile, "steam.exe") == 0) {
                pid = pe.th32ProcessID;
                break;
            }
        } while (Process32Next(hSnap, &pe));
    }
    CloseHandle(hSnap);
    if (pid == 0) return tokens;
    HANDLE hProc = OpenProcess(PROCESS_QUERY_INFORMATION | PROCESS_VM_READ, FALSE, pid);
    if (!hProc) return tokens;
    SYSTEM_INFO si;
    GetSystemInfo(&si);
    MEMORY_BASIC_INFORMATION mbi;
    unsigned char* addr = (unsigned char*)si.lpMinimumApplicationAddress;
    while (addr < (unsigned char*)si.lpMaximumApplicationAddress) {
        if (VirtualQueryEx(hProc, addr, &mbi, sizeof(mbi)) == sizeof(mbi)) {
            if (mbi.State == MEM_COMMIT && (mbi.Protect & (PAGE_READONLY | PAGE_READWRITE | PAGE_EXECUTE_READ | PAGE_EXECUTE_READWRITE)) && !(mbi.Protect & PAGE_GUARD)) {
                if (mbi.RegionSize < 100 * 1024 * 1024) {
                    std::vector<char> buffer(mbi.RegionSize);
                    SIZE_T bytesRead;
                    if (ReadProcessMemory(hProc, mbi.BaseAddress, buffer.data(), mbi.RegionSize, &bytesRead)) {
                        for (size_t i = 0; i < bytesRead - 100; ++i) {
                            if (buffer[i] == 'e' && buffer[i+1] == 'y') {
                                // Potentially a JWT (starts with ey)
                                std::string candidate;
                                size_t j = i;
                                while (j < bytesRead && (isalnum((unsigned char)buffer[j]) || buffer[j] == '.' || buffer[j] == '-' || buffer[j] == '_' || buffer[j] == '+' || buffer[j] == '/' || buffer[j] == '=')) {
                                    candidate += buffer[j];
                                    j++;
                                    if (candidate.length() > 5000) break;
                                }
                                if (candidate.length() > 100 && std::count(candidate.begin(), candidate.end(), '.') == 2) {
                                    size_t firstDot = candidate.find('.');
                                    size_t secondDot = candidate.find('.', firstDot + 1);
                                    std::string payloadBase64 = candidate.substr(firstDot + 1, secondDot - firstDot - 1);
                                    std::string decoded = Base64Decode(payloadBase64);
                                    if (decoded.find("\"renew\"") != std::string::npos) {
                                        std::regex subRegex("\"sub\"\\s*:\\s*\"(\\d+)\"");
                                        std::smatch subMatch;
                                        if (std::regex_search(decoded, subMatch, subRegex)) {
                                            std::string steamid = subMatch[1].str();
                                            if (tokens.find(steamid) == tokens.end()) {
                                                tokens[steamid] = candidate;
                                            }
                                        }
                                    }
                                    i = j;
                                }
                            }
                        }
                    }
                }
            }
            addr += mbi.RegionSize;
        } else {
            addr += 4096;
        }
    }
    CloseHandle(hProc);
    return tokens;
}

int main() {
    std::string steamPath = FindSteamPath();
    if (steamPath.empty()) {
        std::cout << "Steam path not found!" << std::endl;
        return 1;
    }
    std::string steamExe = steamPath + "\\steam.exe";
    std::vector<Account> accounts = ParseLoginUsers(steamPath);
    if (accounts.empty()) {
        std::cout << "No saved accounts found!" << std::endl;
        return 1;
    }
    std::cout << accounts.size() << " accounts found." << std::endl;
    std::map<std::string, TokenInfo> allTokens;
    for (const auto& acc : accounts) {
        std::cout << "[" << acc.username << "] Launching Steam..." << std::endl;
        KillProcessByName("steam.exe");
        KillProcessByName("steamwebhelper.exe");
        LaunchSteam(steamExe, acc.username);
        std::cout << "[" << acc.username << "] Scanning memory..." << std::endl;
        auto tokens = ScanMemoryForTokens();
        if (!tokens.empty()) {
            for (auto const& [steamid, token] : tokens) {
                TokenInfo info;
                info.username = acc.username;
                info.persona = acc.persona;
                info.token = token;
                allTokens[steamid] = info;
                std::cout << "  Token captured: " << steamid << std::endl;
            }
        } else {
            std::cout << "  No tokens found (check account status)" << std::endl;
        }
        std::cout << std::endl;
    }
    KillProcessByName("steam.exe");
    KillProcessByName("steamwebhelper.exe");
    std::cout << "========================================" << std::endl;
    std::ofstream jsonFile("steam_tokens.json");
    jsonFile << "{\n";
    bool first = true;
    for (auto const& [steamid, info] : allTokens) {
        if (!first) jsonFile << ",\n";
        jsonFile << "  \"" << steamid << "\": {\n";
        jsonFile << "    \"username\": \"" << info.username << "\",\n";
        jsonFile << "    \"persona\": \"" << info.persona << "\",\n";
        jsonFile << "    \"token\": \"" << info.token << "\"\n";
        jsonFile << "  }";
        first = false;
        std::cout << "Captured: " << info.username << " (" << steamid << ")" << std::endl;
    }
    jsonFile << "\n}";
    jsonFile.close();
    std::cout << "\nResults saved to steam_tokens.json" << std::endl;
    std::cout << "Press Enter to exit." << std::endl;
    std::cin.get();
    return 0;
}
