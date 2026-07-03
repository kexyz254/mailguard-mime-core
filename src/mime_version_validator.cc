// mime_version_validator.cc – Parses MIME-Version headers
#include "mailguard/mime_version_validator.h"
#include <cstdlib>
#include <cstring>
#include <string>

namespace mailguard {

bool parse_mime_version(const std::string& header_value,
                        int* major, int* minor) {
    if (header_value.empty()) return false;

    const char* p = header_value.c_str();
    char* end = nullptr;

    // Parse major version
    long maj = std::strtol(p, &end, 10);
    if (end == p || maj < 0) return false;
    if (major) *major = static_cast<int>(maj);

    // Expect a dot
    if (*end != '.') return false;
    p = end + 1;

    // Parse minor version
    long min = std::strtol(p, &end, 10);
    if (end == p || min < 0) return false;
    if (minor) *minor = static_cast<int>(min);

    // Ensure no trailing non‑whitespace characters
    while (*end && (*end == ' ' || *end == '\t')) ++end;
    return *end == '\0';
}

} // namespace mailguard