// dkim_signature_parser.cc - Full DKIM-Signature tag parser.

#include "mailguard/dkim_signature_parser.h"
#include <algorithm>
#include <cctype>
#include <string>
#include <vector>
#include <utility>

namespace mailguard {

namespace {

void skip_ws(const std::string& s, size_t& pos, size_t len) {
    while (pos < len && (s[pos] == ' ' || s[pos] == '\t' || s[pos] == '\r' || s[pos] == '\n')) ++pos;
}

std::pair<std::string, std::string> parse_tag_value(const std::string& s, size_t& pos, size_t len) {
    skip_ws(s, pos, len);
    if (pos >= len || s[pos] == ';') { ++pos; return {}; }
    std::string tag;
    while (pos < len && s[pos] != '=' && s[pos] != ';' && s[pos] != ' ' && s[pos] != '\t') {
        tag.push_back(static_cast<char>(std::tolower(s[pos++])));
    }
    if (pos >= len) return {};
    while (pos < len && (s[pos] == ' ' || s[pos] == '\t')) ++pos;
    if (pos < len && s[pos] == '=') ++pos; else return {};
    while (pos < len && (s[pos] == ' ' || s[pos] == '\t')) ++pos;

    std::string value;
    while (pos < len) {
        if (s[pos] == '\r' && pos + 1 < len && s[pos + 1] == '\n') {
            size_t next = pos + 2;
            if (next < len && (s[next] == ' ' || s[next] == '\t')) {
                pos = next;
                while (pos < len && (s[pos] == ' ' || s[pos] == '\t')) ++pos;
                value.push_back(' '); // unfold
                continue;
            } else break;
        }
        if (s[pos] == ';' || s[pos] == '\r' || s[pos] == '\n') break;
        value.push_back(s[pos++]);
    }
    while (!value.empty() && (value.back() == ' ' || value.back() == '\t')) value.pop_back();
    return {tag, value};
}

} // anonymous namespace

dkim_signature parse_dkim_signature(const std::string& header_value) {
    dkim_signature sig;
    size_t pos = 0;
    size_t len = header_value.size();
    while (pos < len) {
        auto tv = parse_tag_value(header_value, pos, len);
        if (tv.first.empty()) break;
        if (tv.first == "v") continue;
        else if (tv.first == "a") sig.algorithm = tv.second;
        else if (tv.first == "b") sig.signature = tv.second;
        else if (tv.first == "bh") sig.body_hash = tv.second;
        else if (tv.first == "c") sig.canonicalization = tv.second;
        else if (tv.first == "d") sig.domain = tv.second;
        else if (tv.first == "h") {
            std::string hdr;
            for (char c : tv.second) {
                if (c == ':') {
                    if (!hdr.empty()) { sig.signed_headers.push_back(hdr); hdr.clear(); }
                } else if (!std::isspace(c)) {
                    hdr.push_back(static_cast<char>(std::tolower(c)));
                }
            }
            if (!hdr.empty()) sig.signed_headers.push_back(hdr);
        }
        else if (tv.first == "i") sig.identity = tv.second;
        else if (tv.first == "l") continue; // body length, ignore
        else if (tv.first == "s") sig.selector = tv.second;
        else if (tv.first == "t") continue; // signature timestamp
        else if (tv.first == "x") continue; // expiration time
        else if (tv.first == "z") continue; // copied header fields
        skip_ws(header_value, pos, len);
        if (pos < len && header_value[pos] == ';') ++pos;
    }
    return sig;
}

} // namespace mailguard