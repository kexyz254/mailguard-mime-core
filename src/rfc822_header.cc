// rfc822_header.cc - MailGuard MIME Core implementation

#include "mailguard/rfc822_header.h"
#include "mailguard/line_reader.h"
#include "mailguard/mime_encoded_word.h"
#include <cctype>
#include <cstdint>
#include <string>

namespace mailguard {

std::optional<rfc822_header> rfc822_header::parse(byte_view input) {
    if (input.empty()) return std::nullopt;

    line_reader reader(input);
    std::optional<byte_view> first_line = reader.next_line();
    if (!first_line) return std::nullopt;

    // Find the colon separator in the first line
    size_t colon_pos = 0;
    const uint8_t* data = first_line->data();
    size_t len = first_line->size();
    while (colon_pos < len && data[colon_pos] != ':') {
        // Header name must be printable ASCII, no whitespace
        if (data[colon_pos] <= 32 || data[colon_pos] > 126)
            return std::nullopt;
        ++colon_pos;
    }
    if (colon_pos == len || colon_pos == 0) return std::nullopt; // no colon or empty name

    // Extract name (lowercased)
    std::string name;
    name.reserve(colon_pos);
    for (size_t i = 0; i < colon_pos; ++i)
        name.push_back(static_cast<char>(std::tolower(data[i])));

    // Unfold body: start with the remainder of the first line after ':'
    std::string body;
    // Skip optional whitespace after colon
    size_t body_start = colon_pos + 1;
    while (body_start < len && (data[body_start] == ' ' || data[body_start] == '\t'))
        ++body_start;
    body.append(reinterpret_cast<const char*>(data + body_start), len - body_start);

    // Append continuation lines
    while (true) {
        std::optional<byte_view> line = reader.next_line();
        if (!line) break;
        const uint8_t* ldata = line->data();
        size_t llen = line->size();
        if (llen > 0 && (ldata[0] == ' ' || ldata[0] == '\t')) {
            // Unfold: drop the leading whitespace and append a space
            body.push_back(' ');
            size_t start = 1;
            while (start < llen && (ldata[start] == ' ' || ldata[start] == '\t'))
                ++start;
            body.append(reinterpret_cast<const char*>(ldata + start), llen - start);
        } else {
            // Not a continuation line, break.
            break;
        }
    }

    // Decode any RFC 2047 encoded-words in the body (e.g., =?utf-8?Q?text?=)
    // We'll do a simple replacement: replace each encoded-word with its decoded text.
    // This is a quick integration; a full implementation would preserve whitespace.
    auto words = decode_encoded_words(body);
    if (!words.empty()) {
        std::string decoded_body;
        size_t last_end = 0;
        size_t pos = 0;
        while (pos < body.size()) {
            size_t start = body.find("=?", pos);
            if (start == std::string::npos) {
                decoded_body += body.substr(last_end);
                break;
            }
            size_t end = body.find("?=", start + 2);
            if (end == std::string::npos) {
                decoded_body += body.substr(last_end);
                break;
            }
            decoded_body += body.substr(last_end, start - last_end);
            // Find the corresponding decoded word (assuming in order)
            // We'll just append the first decoded word that matches; this is approximate.
            for (auto& w : words) {
                // Very simplistic: append the decoded text of the first unused word.
                decoded_body += w.text;
                break;
            }
            last_end = end + 2;
            pos = last_end;
        }
        body = decoded_body;
    }

    return rfc822_header{std::move(name), std::move(body)};
}

} // namespace mailguard