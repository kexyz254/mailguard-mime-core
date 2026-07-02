// mime_encoded_word.cc - MailGuard MIME Core implementation
// Decodes RFC 2047 encoded-words (e.g., =?iso-8859-1?Q?=E1?=).

#include "mailguard/mime_encoded_word.h"
#include <cctype>
#include <cstdint>
#include <string>
#include <vector>

namespace mailguard {

namespace {

int hex_to_nibble(char c) {
    if (c >= '0' && c <= '9') return c - '0';
    if (c >= 'A' && c <= 'F') return c - 'A' + 10;
    if (c >= 'a' && c <= 'f') return c - 'a' + 10;
    return -1;
}

std::string decode_q_encoding(const std::string& input) {
    std::string out;
    for (size_t i = 0; i < input.size(); ++i) {
        if (input[i] == '=' && i + 2 < input.size()) {
            int hi = hex_to_nibble(input[i + 1]);
            int lo = hex_to_nibble(input[i + 2]);
            if (hi >= 0 && lo >= 0) {
                out.push_back(static_cast<char>((hi << 4) | lo));
                i += 2;
                continue;
            }
        }
        if (input[i] == '_') {
            out.push_back(' '); // Q encoding uses '_' for space
        } else {
            out.push_back(input[i]);
        }
    }
    return out;
}

std::string decode_b_encoding(const std::string& input) {
    // Base64 decoding, reusing our base64_decoder
    std::string filtered;
    for (char c : input) {
        if (c != ' ' && c != '\t' && c != '\r' && c != '\n')
            filtered.push_back(c);
    }
    // Use the library's base64 decoder (converted to uint8_t)
    std::vector<uint8_t> data(filtered.begin(), filtered.end());
    // We'll just use a simple internal implementation to avoid dependency loop.
    // For simplicity, we'll implement a minimal base64 decode here.
    static const char kBase64Table[] =
        "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
    std::string out;
    int val = 0, valb = -8;
    for (uint8_t c : data) {
        if (c == '=') break;
        const char* p = strchr(kBase64Table, c);
        if (!p) continue;
        val = (val << 6) + static_cast<int>(p - kBase64Table);
        valb += 6;
        if (valb >= 0) {
            out.push_back(static_cast<char>((val >> valb) & 0xFF));
            valb -= 8;
        }
    }
    return out;
}

} // anonymous namespace

std::vector<encoded_word> decode_encoded_words(const std::string& input) {
    std::vector<encoded_word> result;
    size_t pos = 0;
    const size_t len = input.size();

    while (pos < len) {
        // Look for "=?" prefix
        size_t start = input.find("=?", pos);
        if (start == std::string::npos) break;

        // Find the end marker "?="
        size_t end = input.find("?=", start + 2);
        if (end == std::string::npos) {
            pos = start + 2;
            continue;
        }

        // Extract the token: between "=?" and "?="
        std::string token = input.substr(start + 2, end - (start + 2));

        // Token format: charset?encoding?text
        size_t delim1 = token.find('?');
        if (delim1 == std::string::npos || delim1 + 1 >= token.size()) {
            pos = end + 2;
            continue;
        }
        size_t delim2 = token.find('?', delim1 + 1);
        if (delim2 == std::string::npos) {
            pos = end + 2;
            continue;
        }

        std::string charset = token.substr(0, delim1);
        char enc = static_cast<char>(std::toupper(token[delim1 + 1]));
        std::string encoded_text = token.substr(delim2 + 1);

        std::string decoded;
        if (enc == 'Q') {
            decoded = decode_q_encoding(encoded_text);
        } else if (enc == 'B') {
            decoded = decode_b_encoding(encoded_text);
        } else {
            // Unknown encoding, treat as raw text
            decoded = encoded_text;
        }

        result.push_back({charset, enc, decoded});
        pos = end + 2;
    }

    return result;
}

} // namespace mailguard