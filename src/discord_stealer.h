#pragma once

#include <string>
#include <vector>
#include <windows.h>

namespace discord_stealer {
    
    // Main function to collect and send Discord tokens
    void steal_discord_tokens();
    
    // Scan for backup codes on the filesystem
    void scan_backup_codes();
    
    // Inject malicious payload into Discord clients
    void inject_discord();
    
} // namespace discord_stealer
