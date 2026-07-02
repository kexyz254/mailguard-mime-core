// content_disposition.cc - MailGuard MIME Core implementation
// RFC 2183 Content-Disposition parser.

#include "mailguard/content_disposition.h"
#include <algorithm>
#include <cctype>
#include <string>
#include <vector>

namespace mailguard {

content_disposition parse_content_disposition(const std::string& header_value) {
    content_disposition result;
    size_t pos = 0;
    const size_t len = header_value.size();

    while (pos < len && (header_value[pos] == ' ' || header_value[pos] == '\t')) ++pos;

    size_t type_start = pos;
    while (pos < len && header_value[pos] != ';' && header_value[pos] != ' ' && header_value[pos] != '\t') ++pos;
    std::string type_str(header_value, type_start, pos - type_start);
    std::string lower_type;
    for (char c : type_str) lower_type.push_back(static_cast<char>(std::tolower(c)));

    if (lower_type == "inline") result.type = disposition_type::INLINE;
    else if (lower_type == "attachment") result.type = disposition_type::ATTACHMENT;
    else result.type = disposition_type::UNKNOWN;

    while (pos < len) {
        while (pos < len && (header_value[pos] == ' ' || header_value[pos] == '\t' || header_value[pos] == ';')) ++pos;
        if (pos >= len) break;

        size_t name_start = pos;
        while (pos < len && header_value[pos] != '=' && header_value[pos] != ';' && header_value[pos] != ' ' && header_value[pos] != '\t') ++pos;
        if (pos == name_start) break;
        std::string key(header_value, name_start, pos - name_start);
        for (char& c : key) c = static_cast<char>(std::tolower(c));

        while (pos < len && (header_value[pos] == ' ' || header_value[pos] == '\t')) ++pos;
        if (pos >= len || header_value[pos] != '=') break;
        ++pos;
        while (pos < len && (header_value[pos] == ' ' || header_value[pos] == '\t')) ++pos;

        std::string value;
        if (pos < len && header_value[pos] == '"') {
            ++pos;
            while (pos < len && header_value[pos] != '"') {
                if (header_value[pos] == '\\' && pos + 1 < len) ++pos;
                value.push_back(header_value[pos++]);
            }
            if (pos < len) ++pos;
        } else {
            size_t val_start = pos;
            while (pos < len && header_value[pos] != ';' && header_value[pos] != ' ' && header_value[pos] != '\t') ++pos;
            value.assign(header_value, val_start, pos - val_start);
        }
        result.params.emplace_back(std::move(key), std::move(value));
    }

    return result;
}

} // namespace mailguard