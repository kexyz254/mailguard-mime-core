// header_params.cc - MailGuard MIME Core implementation

#include "mailguard/header_params.h"
#include <cctype>
#include <string>

namespace mailguard {

std::vector<param_t> parse_header_params(const std::string& body) {
    std::vector<param_t> params;
    size_t pos = 0;
    const size_t len = body.size();

    // Skip leading whitespace
    while (pos < len && (body[pos] == ' ' || body[pos] == '\t')) ++pos;

    while (pos < len && body[pos] == ';') {
        ++pos; // skip ';'
        // Skip whitespace after ';'
        while (pos < len && (body[pos] == ' ' || body[pos] == '\t')) ++pos;

        // Read attribute name
        size_t name_start = pos;
        while (pos < len && body[pos] != '=' && body[pos] != ';' && body[pos] != ' ' && body[pos] != '\t') ++pos;
        if (pos == name_start) break; // missing attribute
        std::string key(body, name_start, pos - name_start);
        for (char& c : key) c = static_cast<char>(std::tolower(c));

        // Skip whitespace before '='
        while (pos < len && (body[pos] == ' ' || body[pos] == '\t')) ++pos;
        if (pos >= len || body[pos] != '=') break; // expected '='
        ++pos; // skip '='
        while (pos < len && (body[pos] == ' ' || body[pos] == '\t')) ++pos;

        // Read value (possibly quoted)
        std::string value;
        if (pos < len && body[pos] == '"') {
            ++pos; // opening quote
            while (pos < len && body[pos] != '"') {
                if (body[pos] == '\\' && pos + 1 < len) {
                    ++pos; // skip backslash, take next char as literal
                }
                value.push_back(body[pos++]);
            }
            if (pos < len) ++pos; // closing quote
        } else {
            size_t val_start = pos;
            while (pos < len && body[pos] != ';' && body[pos] != ' ' && body[pos] != '\t') ++pos;
            value.assign(body, val_start, pos - val_start);
        }

        params.emplace_back(std::move(key), std::move(value));

        // Skip any trailing whitespace before next semicolon
        while (pos < len && (body[pos] == ' ' || body[pos] == '\t')) ++pos;
    }

    return params;
}

} // namespace mailguard