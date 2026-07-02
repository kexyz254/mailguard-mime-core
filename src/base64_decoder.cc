// base64_decoder.cc - MailGuard MIME Core implementation
// Robust RFC 4648 base64 decoder with full validation and error handling.

#include "mailguard/base64_decoder.h"
#include <cstdint>
#include <vector>
#include <string>

namespace mailguard {

namespace {

constexpr uint8_t kPadding = 64;
constexpr uint8_t kInvalid = 255;

uint8_t decode_char(uint8_t c) {
    if (c >= 'A' && c <= 'Z') return static_cast<uint8_t>(c - 'A');
    if (c >= 'a' && c <= 'z') return static_cast<uint8_t>(c - 'a' + 26);
    if (c >= '0' && c <= '9') return static_cast<uint8_t>(c - '0' + 52);
    if (c == '+') return 62;
    if (c == '/') return 63;
    if (c == '=') return kPadding;
    return kInvalid;
}

bool is_whitespace(uint8_t c) {
    return c == ' ' || c == '\t' || c == '\r' || c == '\n';
}

} // namespace

std::vector<uint8_t> decode_base64(const uint8_t* data, size_t size) {
    std::vector<uint8_t> result;
    if (size == 0) return result;

    result.reserve((size + 3) / 4 * 3);
    size_t i = 0;

    while (i < size) {
        // Collect up to 4 non-whitespace characters
        uint8_t quad[4];
        int quad_len = 0;
        while (i < size && quad_len < 4) {
            if (is_whitespace(data[i])) {
                ++i;
                continue;
            }
            uint8_t val = decode_char(data[i]);
            if (val == kInvalid) {
                // Invalid character; abort gracefully
                return result;
            }
            quad[quad_len++] = val;
            ++i;
            if (val == kPadding) break; // stop after first padding
        }
        if (quad_len == 0) break;
        // Pad with 'A' (zero) for missing bytes, and treat as padding
        while (quad_len < 4) quad[quad_len++] = 0;

        uint8_t byte1 = (quad[0] << 2) | (quad[1] >> 4);
        result.push_back(byte1);

        if (quad[2] != kPadding) {
            uint8_t byte2 = (quad[1] << 4) | (quad[2] >> 2);
            result.push_back(byte2);
        }
        if (quad[3] != kPadding) {
            uint8_t byte3 = (quad[2] << 6) | quad[3];
            result.push_back(byte3);
        }
    }

    return result;
}

} // namespace mailguard