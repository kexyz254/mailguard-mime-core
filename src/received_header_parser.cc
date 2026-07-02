// received_header_parser.cc - Parses Received headers using keyword matching.

#include "mailguard/received_header_parser.h"
#include <string>
#include <vector>
#include <utility>

namespace mailguard {

namespace {

void skip_ws(const std::string& s, size_t& pos, size_t len) {
    while (pos < len && (s[pos] == ' ' || s[pos] == '\t')) ++pos;
}

std::string read_until_keyword(const std::string& s, size_t& pos, size_t len) {
    std::string tok;
    while (pos < len) {
        if (s[pos] == ' ' || s[pos] == '\t' || s[pos] == ';') {
            skip_ws(s, pos, len);
            // Check if next token is a known keyword
            if (pos < len && std::isalpha(s[pos])) {
                size_t saved = pos;
                std::string key;
                while (pos < len && std::isalpha(s[pos])) key.push_back(s[pos++]);
                pos = saved; // rewind
                if (key == "from" || key == "by" || key == "for" || key == "with" || key == "id" || key == "via")
                    break;
            }
            tok.push_back(' ');
            continue;
        }
        if (s[pos] == '\r' || s[pos] == '\n') break;
        tok.push_back(s[pos++]);
    }
    while (!tok.empty() && tok.back() == ' ') tok.pop_back();
    return tok;
}

} // anonymous namespace

std::optional<received_data> parse_received_header(const std::string& header) {
    received_data rd;
    size_t pos = 0;
    size_t len = header.size();
    skip_ws(header, pos, len);

    // Parse semi-structured keywords
    while (pos < len) {
        std::string key;
        while (pos < len && std::isalpha(header[pos])) key.push_back(header[pos++]);
        if (key.empty()) { ++pos; continue; }
        skip_ws(header, pos, len);
        std::string value = read_until_keyword(header, pos, len);
        if (key == "from") rd.from = value;
        else if (key == "by") rd.by = value;
        else if (key == "for") rd.for_ = value;
        else if (key == "with") rd.with = value;
        else if (key == "id") rd.id = value;
        else if (key == "via") rd.via = value;
        else if (key == "envelope-from") rd.from = value;
        skip_ws(header, pos, len);
        if (pos < len && header[pos] == ';') ++pos;
        skip_ws(header, pos, len);
    }
    if (rd.from.empty() && rd.by.empty()) return std::nullopt;
    return rd;
}

} // namespace mailguard