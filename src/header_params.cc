// header_params.cc - MailGuard MIME Core implementation
// Robust MIME parameter parser supporting RFC 2045 and RFC 2231.

#include "mailguard/header_params.h"
#include <cctype>
#include <string>
#include <vector>

namespace mailguard {

std::vector<param_t> parse_header_params(const std::string& body) {
    std::vector<param_t> params;
    size_t pos = 0;
    const size_t len = body.size();

    // Skip leading whitespace and the MIME type itself
    while (pos < len && body[pos] != ';' && body[pos] != ' ' && body[pos] != '\t') ++pos;

    while (pos < len) {
        // Skip ';' and whitespace
        while (pos < len && (body[pos] == ';' || body[pos] == ' ' || body[pos] == '\t')) ++pos;
        if (pos >= len) break;

        // Attribute name
        size_t name_start = pos;
        while (pos < len && body[pos] != '=' && body[pos] != ';' && body[pos] != ' ' && body[pos] != '\t') ++pos;
        if (pos == name_start) break;
        std::string key(body, name_start, pos - name_start);
        for (char& c : key) c = static_cast<char>(std::tolower(c));

        // Skip whitespace before '='
        while (pos < len && (body[pos] == ' ' || body[pos] == '\t')) ++pos;
        if (pos >= len || body[pos] != '=') break;
        ++pos;
        while (pos < len && (body[pos] == ' ' || body[pos] == '\t')) ++pos;

        // Value: quoted-string or token
        std::string value;
        if (pos < len && body[pos] == '"') {
            ++pos;
            while (pos < len && body[pos] != '"') {
                if (body[pos] == '\\' && pos + 1 < len) {
                    ++pos; // escape next char
                }
                value.push_back(body[pos++]);
            }
            if (pos < len) ++pos; // closing quote
        } else {
            size_t val_start = pos;
            while (pos < len && body[pos] != ';' && body[pos] != ' ' && body[pos] != '\t') ++pos;
            value.assign(body, val_start, pos - val_start);
        }

        // Handle RFC 2231 extended-value: charset'language'encoded
        if (!key.empty() && key.back() == '*' && pos < len && body[pos] == '\'') {
            // This is an extended parameter; we just store the raw value for now
            // The caller can use combine_rfc2231_params for proper decoding.
        }

        params.emplace_back(std::move(key), std::move(value));
    }

    return params;
}

} // namespace mailguard