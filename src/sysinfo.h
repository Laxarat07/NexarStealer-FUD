#pragma once

#include <string>
#include <vector>

namespace sysinfo {

// Get computer name
std::string get_computer_name();

// Get username
std::string get_username();

// Get OS version info
std::string get_os_version();

// Get CPU info (model, cores)
std::string get_cpu_info();

// Get total and available RAM in MB
std::string get_ram_info();

// Get disk drives information
std::string get_disk_info();

// Get public IP address (using external service)
std::string get_public_ip();

// Get local IP addresses
std::vector<std::string> get_local_ips();

// Get Windows product key (optional)
std::string get_windows_key();

// Get all info as a formatted string
std::string collect_all_info();

// Get system UUID or hardware ID
std::string get_system_uuid();

// Get graphics card info
std::string get_gpu_info();

// Get screen resolution
std::string get_screen_info();



// Get antivirus status
std::string get_av_status();

// Get geolocation based on IP
std::string get_location();

// Get system uptime
std::string get_uptime();

// Capture screenshot and save to file
bool capture_screenshot(const std::string& filepath);

} // namespace sysinfo