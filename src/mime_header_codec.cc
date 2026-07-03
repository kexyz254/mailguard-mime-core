// mime_header_codec.cc – RFC 2047 header codec implementation
#include "mailguard/mime_header_codec.h"
#include <cctype>
#include <cstdint>
#include <string>
#include <vector>
#include <algorithm>
#include <stdexcept>

namespace mailguard {

namespace {

// Hex digit helpers
char hex_digit(uint8_t nibble) {
    return nibble < 10 ? static_cast<char>('0' + nibble) : static_cast<char>('A' + nibble - 10);
}

int dehex(char c) {
    if (c >= '0' && c <= '9') return c - '0';
    if (c >= 'A' && c <= 'F') return c - 'A' + 10;
    if (c >= 'a' && c <= 'f') return c - 'a' + 10;
    return -1;
}

// Base64 encode a byte sequence
std::string base64_encode(const std::string& input) {
    static const char table[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
    std::string out;
    out.reserve(((input.size() + 2) / 3) * 4);
    int val = 0;
    int valb = -6;
    for (uint8_t c : input) {
        val = (val << 8) + c;
        valb += 8;
        while (valb >= 0) {
            out.push_back(table[(val >> valb) & 0x3F]);
            valb -= 6;
        }
    }
    if (valb > -6) out.push_back(table[((val << 8) >> (valb + 8)) & 0x3F]);
    while (out.size() % 4) out.push_back('=');
    return out;
}

// Quoted-Printable (Q) encode a byte sequence
std::string qp_encode(const std::string& input) {
    std::string out;
    for (uint8_t c : input) {
        if (c == ' ') out += '_';
        else if (isalnum(c) || c == '!' || c == '*' || c == '+' || c == '-' || c == '/' ||
                 c == '.' || c == '=' || c == '?' || c == '_') out.push_back(c);
        else {
            out.push_back('=');
            out.push_back(hex_digit(c >> 4));
            out.push_back(hex_digit(c & 0xF));
        }
    }
    return out;
}

// Detect if a string contains non-ASCII bytes
bool is_ascii(const std::string& s) {
    for (char c : s) if (static_cast<uint8_t>(c) > 127) return false;
    return true;
}

// Extract charset from an encoded word (e.g., "UTF-8?Q?text" -> "UTF-8")
std::string extract_charset(const std::string& token) {
    size_t q = token.find('?');
    return (q != std::string::npos) ? token.substr(0, q) : "";
}

// Extract encoding type (Q or B) from an encoded word
mime_encoding extract_encoding(const std::string& token) {
    size_t q1 = token.find('?');
    if (q1 == std::string::npos) return mime_encoding::Q; // default
    size_t q2 = token.find('?', q1 + 1);
    if (q2 == std::string::npos) return mime_encoding::Q;
    char enc = toupper(token[q1 + 1]);
    return (enc == 'B') ? mime_encoding::B : mime_encoding::Q;
}

// Extract the encoded text part from an encoded word
std::string extract_encoded_text(const std::string& token) {
    size_t q1 = token.find('?');
    if (q1 == std::string::npos) return token;
    size_t q2 = token.find('?', q1 + 1);
    if (q2 == std::string::npos) return token.substr(q1 + 1);
    return token.substr(q2 + 1);
}

} // anonymous namespace

std::vector<decoded_word> decode_header(const std::string& header_value) {
    std::vector<decoded_word> result;
    size_t pos = 0;
    while (pos < header_value.size()) {
        size_t start = header_value.find("=?", pos);
        if (start == std::string::npos) break;
        size_t end = header_value.find("?=", start + 2);
        if (end == std::string::npos) { pos = start + 2; continue; }
        std::string token = header_value.substr(start + 2, end - start - 2);
        decoded_word dw;
        dw.charset = extract_charset(token);
        dw.encoding = extract_encoding(token);
        std::string encoded_text = extract_encoded_text(token);

        if (dw.encoding == mime_encoding::B) {
            // Base64 decode
            std::string filtered;
            for (char c : encoded_text) if (!isspace(c)) filtered.push_back(c);
            // Use our existing base64 decoder? For simplicity, inline B decode
            std::string decoded;
            int val = 0, valb = -8;
            for (uint8_t c : filtered) {
                if (c == '=') break;
                int idx = -1;
                if (c >= 'A' && c <= 'Z') idx = c - 'A';
                else if (c >= 'a' && c <= 'z') idx = c - 'a' + 26;
                else if (c >= '0' && c <= '9') idx = c - '0' + 52;
                else if (c == '+') idx = 62;
                else if (c == '/') idx = 63;
                if (idx == -1) continue;
                val = (val << 6) + idx;
                valb += 6;
                if (valb >= 0) {
                    decoded.push_back(static_cast<char>((val >> valb) & 0xFF));
                    valb -= 8;
                }
            }
            dw.text = decoded;
        } else { // Q encoding
            std::string decoded;
            for (size_t i = 0; i < encoded_text.size(); ++i) {
                if (encoded_text[i] == '_') decoded.push_back(' ');
                else if (encoded_text[i] == '=' && i + 2 < encoded_text.size()) {
                    int hi = dehex(encoded_text[i+1]), lo = dehex(encoded_text[i+2]);
                    if (hi >= 0 && lo >= 0) {
                        decoded.push_back(static_cast<char>((hi << 4) | lo));
                        i += 2;
                    } else decoded.push_back(encoded_text[i]);
                } else decoded.push_back(encoded_text[i]);
            }
            dw.text = decoded;
        }
        result.push_back(dw);
        pos = end + 2;
    }
    return result;
}

std::string encode_word(const std::string& word, const std::string& charset,
                        mime_encoding enc) {
    if (is_ascii(word)) return word;
    std::string encoded_text = (enc == mime_encoding::B) ? base64_encode(word) : qp_encode(word);
    std::string tag = (enc == mime_encoding::B) ? "?B?" : "?Q?";
    return "=?" + charset + tag + encoded_text + "?=";
}

std::string encode_phrase(const std::string& phrase, const std::string& charset) {
    if (is_ascii(phrase)) return phrase;
    // Split by spaces, encode each word individually, join with spaces
    std::string result;
    std::string word;
    for (char c : phrase) {
        if (c == ' ') {
            if (!word.empty()) {
                if (!result.empty()) result += ' ';
                result += encode_word(word, charset);
                word.clear();
            }
        } else {
            word.push_back(c);
        }
    }
    if (!word.empty()) {
        if (!result.empty()) result += ' ';
        result += encode_word(word, charset);
    }
    return result;
}

} // namespace mailguard
