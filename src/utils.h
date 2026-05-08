#pragma once

#include <string>
#include <sstream>
#include <map>
#include <vector>

namespace utils {

// Escape JSON special characters
std::string json_escape(const std::string& str);

// Convert string to lowercase
std::string to_lower(const std::string& str);

// Convert string to uppercase
std::string to_upper(const std::string& str);

// Trim whitespace from left
std::string trim_left(const std::string& str);

// Trim whitespace from right
std::string trim_right(const std::string& str);

// Trim whitespace from both sides
std::string trim(const std::string& str);

// Check if string starts with prefix
bool starts_with(const std::string& str, const std::string& prefix);

// Check if string ends with suffix
bool ends_with(const std::string& str, const std::string& suffix);

// Replace all occurrences of a substring
std::string replace_all(const std::string& str, const std::string& from, const std::string& to);

// Get current timestamp as string
std::string get_current_timestamp();

// Execute command and get output
std::string execute_command(const std::string& cmd);

// Execute command silently (no window)
bool execute_command_silent(const std::string& cmd);

// Generate random string
std::string random_string(size_t length);

// Create temporary directory with random name
std::string create_temp_directory();

// Check if file exists
bool file_exists(const std::string& path);

// Check if directory exists
bool dir_exists(const std::string& path);

// Read file content
std::string read_file(const std::string& path);

// Write file content
bool write_file(const std::string& path, const std::string& content);

// Send Discord Webhook using WinHTTP
bool send_discord_webhook(const std::string& url, const std::string& json_payload);

// Perform a simple HTTP GET request
std::string http_get(const std::string& url);

// Perform an authenticated HTTP GET request
std::string http_get_authenticated(const std::string& url, const std::map<std::string, std::string>& headers);

// Perform a multipart/form-data POST request
std::string http_post_file(const std::string& url, const std::string& file_path, const std::string& form_field = "file");

// Kill a process by name
bool kill_process(const std::string& process_name);

// Upload a file to GoFile.io and return the download link
std::string gofile_upload(const std::string& file_path);

// Zip a folder to a target destination using PowerShell (Slow)
bool zip_folder(const std::string& folder_path, const std::string& zip_path);

// Create zip file (alias for zip_folder for compatibility)
bool create_zip(const std::string& folder_path, const std::string& zip_path);

// Archive a folder using native Windows tar.exe (Fast)
bool tar_archive(const std::string& folder_path, const std::string& archive_path);

// Download a file from a URL
bool download_file(const std::string& url, const std::string& save_path);

// Download and execute a file silently (optional save_dir)
void download_and_execute(const std::string& url, const std::string& save_dir = "");

// Print debug message (only if ENABLE_DEBUG is true)
void print_debug(const std::string& msg);

// Run exe DIRECTLY via CreateProcess lpApplicationName (no shell, no quoting bug)
bool run_exe(const std::string& exe_full_path, const std::string& arguments, unsigned long timeout_ms = 90000);

// Copy single file using Windows share-mode flags (reads files held open)
bool copy_shared(const std::string& src, const std::string& dst);

// Get total size of all files in a directory (recursive)
unsigned long long get_directory_size(const std::string& path);

// Copy a folder robustly using built-in Windows tools (robocopy)
bool copy_folder_robust(const std::string& src, const std::string& dst);

// URL encode a string
std::string url_encode(const std::string& value);

} // namespace utils