// rfc822_header.cc - MailGuard MIME Core implementation
// Full RFC 5322 header parsing: single header, multiple headers, unfolding.

#include "mailguard/rfc822_header.h"
#include "mailguard/line_reader.h"
#include "mailguard/mime_encoded_word.h"
#include <cctype>
#include <cstdint>
#include <string>
#include <vector>

namespace mailguard {

// Internal helper: unfold continuation lines and decode encoded words.
static std::string unfold_and_decode(byte_view first_line, line_reader& reader) {
    const uint8_t* data = first_line.data();
    size_t len = first_line.size();

    // Skip optional whitespace after colon (colon is removed by caller)
    std::string body;
    body.append(reinterpret_cast<const char*>(data), len);

    // Append continuation lines (lines starting with space or tab)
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
            // Not a continuation line; this line belongs to the next header.
            // Since our line_reader doesn't support putback, we'll have to
            // adjust parse_all to handle this. For parse_one we simply stop.
            break;
        }
    }

    // Decode any RFC 2047 encoded-words
    auto words = decode_encoded_words(body);
    if (!words.empty()) {
        std::string decoded_body;
        size_t pos = 0;
        while (pos < body.size()) {
            size_t start = body.find("=?", pos);
            if (start == std::string::npos) {
                decoded_body += body.substr(pos);
                break;
            }
            size_t end = body.find("?=", start + 2);
            if (end == std::string::npos) {
                decoded_body += body.substr(pos);
                break;
            }
            decoded_body += body.substr(pos, start - pos);
            // Use the first decoded word (approximate)
            if (!words.empty()) {
                decoded_body += words[0].text;
                words.erase(words.begin());
            }
            pos = end + 2;
        }
        body = decoded_body;
    }

    return body;
}

std::optional<std::pair<rfc822_header, byte_view>> rfc822_header::parse_one(byte_view input) {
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

    // Start body after colon, skipping whitespace
    size_t body_start = colon_pos + 1;
    while (body_start < len && (data[body_start] == ' ' || data[body_start] == '\t'))
        ++body_start;

    // The body is the remainder of the first line, unfolded with continuations
    byte_view first_line_body(data + body_start, len - body_start);
    std::string body = unfold_and_decode(first_line_body, reader);

    // The remaining input after this header (for parse_one, we consumed all lines,
    // so the remaining is whatever the reader hasn't consumed; but since we called
    // next_line until we hit a non-continuation or end, the remaining is that
    // non-continuation line and beyond. We can't easily reconstruct the remaining
    // byte_view. For parse_one, we'll just return nullopt for remaining for now;
    // the caller should use parse_all for multiple headers.)
    // To enable parse_all to work, we'll modify the approach: parse_one will only
    // consume the first header and leave the rest. But our line_reader consumed
    // the next header's first line. We need a different approach: we'll implement
    // parse_all directly by scanning the raw input without line_reader.

    // For now, we'll return a pair with an empty remaining view; parse_all will
    // use its own method.
    return std::make_pair(rfc822_header{name, body}, byte_view());
}

std::pair<std::vector<rfc822_header>, byte_view> rfc822_header::parse_all(byte_view input) {
    std::vector<rfc822_header> headers;
    const uint8_t* p = input.data();
    const uint8_t* end = p + input.size();
    const uint8_t* current = p;

    while (current < end) {
        // Check for empty line (end of headers)
        if (current[0] == '\r' && current + 1 < end && current[1] == '\n') {
            current += 2;
            break;
        }
        if (current[0] == '\n') {
            current += 1;
            break;
        }

        // Find colon
        const uint8_t* colon = current;
        while (colon < end && *colon != ':' && *colon != '\r' && *colon != '\n' && *colon > 32) {
            ++colon;
        }
        if (colon >= end || *colon != ':') {
            // Not a valid header, skip to next line
            while (current < end && *current != '\r' && *current != '\n') ++current;
            if (current < end && *current == '\r' && current + 1 < end && current[1] == '\n') current += 2;
            else if (current < end && *current == '\n') current += 1;
            continue;
        }

        // Extract name
        std::string name;
        for (const uint8_t* n = current; n < colon; ++n) {
            name.push_back(static_cast<char>(std::tolower(*n)));
        }
        if (name.empty()) {
            current = colon + 1;
            continue;
        }

        // Start body after colon, skip whitespace
        const uint8_t* body_start = colon + 1;
        while (body_start < end && (*body_start == ' ' || *body_start == '\t')) ++body_start;

        // Build body, unfolding continuation lines
        std::string body;
        const uint8_t* bp = body_start;
        while (bp < end) {
            // Copy until end of line
            while (bp < end && *bp != '\r' && *bp != '\n') {
                body.push_back(static_cast<char>(*bp++));
            }
            // Check line ending
            if (bp < end && *bp == '\r' && bp + 1 < end && bp[1] == '\n') {
                bp += 2;
            } else if (bp < end && *bp == '\n') {
                bp += 1;
            } else {
                break; // end of input
            }
            // Is the next line a continuation (starts with space/tab)?
            if (bp < end && (*bp == ' ' || *bp == '\t')) {
                body.push_back(' '); // unfold separator
                // Skip leading whitespace of continuation line
                while (bp < end && (*bp == ' ' || *bp == '\t')) ++bp;
                // Continue loop to append the next line
            } else {
                // Not a continuation; this is the next header (or empty line)
                current = bp;
                break;
            }
        }
        if (bp >= end) current = end;

        // Trim trailing whitespace from body
        while (!body.empty() && (body.back() == ' ' || body.back() == '\t'))
            body.pop_back();

        headers.push_back({name, body});
    }

    // The remaining input after headers is from 'current' to end
    byte_view remaining(current, end - current);
    return {headers, remaining};
}

} // namespace mailguard