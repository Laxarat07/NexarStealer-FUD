#pragma once

#include <string>

namespace steam_stealer {

// Copies Steam config folder and ssfn files, zips them, uploads, and sends to Discord
bool steal_steam();

} // namespace steam_stealer
