// mime_encoded_word.cc - Decodes RFC 2047 encoded-words using base64/quote-printable.

#include "mailguard/mime_encoded_word.h"
#include "mailguard/base64_decoder.h"
#include <cctype>
#include <string>
#include <vector>

namespace mailguard {

namespace {

int hex_nibble(char c) {
    if (c >= '0' && c <= '9') return c - '0';
    if (c >= 'A' && c <= 'F') return c - 'A' + 10;
    if (c >= 'a' && c <= 'f') return c - 'a' + 10;
    return -1;
}

std::string decode_q(const std::string& input) {
    std::string out;
    for (size_t i = 0; i < input.size(); ++i) {
        if (input[i] == '=' && i + 2 < input.size()) {
            int hi = hex_nibble(input[i+1]);
            int lo = hex_nibble(input[i+2]);
            if (hi >= 0 && lo >= 0) {
                out.push_back(static_cast<char>((hi << 4) | lo));
                i += 2;
                continue;
            }
        }
        if (input[i] == '_') out.push_back(' ');
        else out.push_back(input[i]);
    }
    return out;
}

std::string decode_b(const std::string& input) {
    // Remove whitespace
    std::string filtered;
    for (char c : input) if (!std::isspace(c)) filtered.push_back(c);
    auto bytes = decode_base64(reinterpret_cast<const uint8_t*>(filtered.data()), filtered.size());
    return std::string(bytes.begin(), bytes.end());
}

} // anonymous namespace

std::vector<encoded_word> decode_encoded_words(const std::string& input) {
    std::vector<encoded_word> result;
    size_t pos = 0;
    const size_t len = input.size();

    while (pos < len) {
        size_t start = input.find("=?", pos);
        if (start == std::string::npos) break;
        size_t end = input.find("?=", start + 2);
        if (end == std::string::npos) { pos = start + 2; continue; }

        std::string token = input.substr(start + 2, end - (start + 2));
        size_t delim1 = token.find('?');
        if (delim1 == std::string::npos || delim1 + 1 >= token.size()) { pos = end + 2; continue; }
        size_t delim2 = token.find('?', delim1 + 1);
        if (delim2 == std::string::npos) { pos = end + 2; continue; }

        std::string charset = token.substr(0, delim1);
        char enc = static_cast<char>(std::toupper(token[delim1 + 1]));
        std::string text = token.substr(delim2 + 1);
        std::string decoded;
        if (enc == 'Q') decoded = decode_q(text);
        else if (enc == 'B') decoded = decode_b(text);
        else decoded = text;

        result.push_back({charset, enc, decoded});
        pos = end + 2;
    }
    return result;
}

} // namespace mailguard