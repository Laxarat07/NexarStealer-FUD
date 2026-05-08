#ifndef CRYPTO_SCANNER_H
#define CRYPTO_SCANNER_H

#include <string>
#include <vector>

namespace crypto_scanner {

// Main function to scan for crypto related data
void scan_and_steal(const std::string& temp_dir);

// Scan for seed phrases in Desktop and Documents
void scan_seeds(const std::string& temp_dir);

// Scan for wallet.dat and other desktop wallet files
void scan_desktop_wallets(const std::string& temp_dir);

} // namespace crypto_scanner

#endif // CRYPTO_SCANNER_H
