#ifndef DEFENDER_UTILS_H
#define DEFENDER_UTILS_H

#include <string>

namespace defender_utils {

// Add current folder and temp to Defender exclusions
void add_exclusions();

// Check if exclusions are already added (optional)
bool is_excluded();

} // namespace defender_utils

#endif // DEFENDER_UTILS_H
