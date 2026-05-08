#ifndef ANTI_ANALYSIS_H
#define ANTI_ANALYSIS_H

#include <string>
#include <vector>

namespace anti_analysis {

// Main check function - returns true if analysis is detected
bool is_analysis_detected();

// Specific checks
bool check_vm_mac();
bool check_vm_files();
bool check_vm_processes();
bool check_sandbox();

// Advanced anti-debug and anti-VM checks from qw.cpp
bool check_debugger();                 // IsDebuggerPresent, NtQueryInformationProcess, hardware breakpoints
bool check_analysis_tools();           // Detection of analysis tools in process list
bool check_hw_breakpoints();           // Hardware breakpoints detection
bool check_cpu();                      // CPU logical cores < 2
bool check_ram();                      // RAM < 6GB
bool check_disk();                     // Disk C: < 100GB
bool check_cpuid_vendor();             // VM vendor strings via CPUID
bool check_xeon_cpu();                 // Server/VM CPU detection (Xeon/EPYC/Broadwell)
bool check_gpu();                      // VM/generic GPU detection
bool check_os_version();               // Windows 10+ required
bool check_vm_mac_extended();          // Extended VM MAC prefixes from qw.cpp

// Self-destruction - deletes the executable if analysis is detected
void self_destruct();

} // namespace anti_analysis

#endif // ANTI_ANALYSIS_H
