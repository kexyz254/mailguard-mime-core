// base64_decoder.cc - MailGuard MIME Core implementation
// RFC 4648 base64 decoding with defensive bounds checking.

#include "mailguard/base64_decoder.h"
#include <cstdint>
#include <vector>
#include <stdexcept>

namespace mailguard {

namespace {

constexpr uint8_t kInvalid = 64;
uint8_t decode_char(uint8_t c) {
    if (c >= 'A' && c <= 'Z') return static_cast<uint8_t>(c - 'A');
    if (c >= 'a' && c <= 'z') return static_cast<uint8_t>(c - 'a' + 26);
    if (c >= '0' && c <= '9') return static_cast<uint8_t>(c - '0' + 52);
    if (c == '+') return 62;
    if (c == '/') return 63;
    if (c == '=') return 64; // padding marker
    return kInvalid;
}

} // anonymous namespace

std::vector<uint8_t> decode_base64(const uint8_t* data, size_t size) {
    std::vector<uint8_t> result;
    if (size == 0) return result;

    // Reserve approximate output size (each 4 chars → 3 bytes)
    result.reserve((size + 3) / 4 * 3);

    size_t i = 0;
    while (i < size) {
        // Skip any whitespace (CR, LF, spaces, tabs)
        if (data[i] == '\r' || data[i] == '\n' || data[i] == ' ' || data[i] == '\t') {
            ++i;
            continue;
        }

        // We need a group of up to 4 characters
        uint8_t quad[4];
        int quad_len = 0;
        for (int j = 0; j < 4 && i < size; ++j) {
            // Skip whitespace inside the quad
            while (i < size && (data[i] == '\r' || data[i] == '\n' || data[i] == ' ' || data[i] == '\t')) ++i;
            if (i >= size) break;
            quad[j] = data[i++];
            quad_len++;
        }
        if (quad_len == 0) break;
        if (quad_len == 1) {
            // Single character is invalid (not a full quanta)
            break;
        }

        uint8_t decoded[4];
        for (int j = 0; j < quad_len; ++j) {
            decoded[j] = decode_char(quad[j]);
            if (decoded[j] == kInvalid) return result; // invalid character, stop decoding
        }

        // The following logic implements standard base64 decoding with padding.
        uint8_t byte1 = (decoded[0] << 2) | (decoded[1] >> 4);
        result.push_back(byte1);
        if (quad_len >= 3 && decoded[2] != 64) {
            uint8_t byte2 = (decoded[1] << 4) | (decoded[2] >> 2);
            result.push_back(byte2);
        }
        if (quad_len == 4 && decoded[3] != 64) {
            uint8_t byte3 = (decoded[2] << 6) | decoded[3];
            result.push_back(byte3);
        }
    }

    return result;
}

} // namespace mailguard