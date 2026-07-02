// quoted_printable.cc - MailGuard MIME Core implementation
// RFC 2045 quoted-printable decoding.

#include "mailguard/quoted_printable.h"
#include <cctype>
#include <cstdint>
#include <vector>

namespace mailguard {

static int hex_val(uint8_t c) {
    if (c >= '0' && c <= '9') return c - '0';
    if (c >= 'A' && c <= 'F') return c - 'A' + 10;
    if (c >= 'a' && c <= 'f') return c - 'a' + 10;
    return -1;
}

std::vector<uint8_t> decode_quoted_printable(const uint8_t* data, size_t size) {
    std::vector<uint8_t> result;
    result.reserve(size); // output size ≤ input

    for (size_t i = 0; i < size; ++i) {
        if (data[i] == '=') {
            // Check for soft line break: "=\r\n" or "=\n"
            if (i + 1 < size && data[i + 1] == '\r' && i + 2 < size && data[i + 2] == '\n') {
                // Soft line break, consume the CRLF
                i += 2;
                continue;
            } else if (i + 1 < size && data[i + 1] == '\n') {
                // Soft line break, LF only
                ++i;
                continue;
            } else if (i + 2 < size) {
                // Hex-encoded byte: =XX
                int high = hex_val(data[i + 1]);
                int low = hex_val(data[i + 2]);
                if (high >= 0 && low >= 0) {
                    result.push_back(static_cast<uint8_t>((high << 4) | low));
                    i += 2;
                    continue;
                }
            }
            // Otherwise, treat as literal '=' (shouldn't happen in valid QP, but be safe)
            result.push_back('=');
        } else {
            result.push_back(data[i]);
        }
    }

    return result;
}

} // namespace mailguard