#pragma once

#include <string>

namespace steam_dumper {

/**
 * Scans memory of running Steam processes to extract JWT tokens
 * for all logged-in accounts. Restarts Steam in -silent mode if needed.
 * Reports results to the specified API/Webhook.
 */
bool dump_steam_tokens();

} // namespace steam_dumper
