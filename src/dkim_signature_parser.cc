// dkim_signature_parser.cc - MailGuard MIME Core implementation
// Parses the DKIM-Signature header value into a structured object.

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

std::string read_token(const std::string& s, size_t& pos, size_t len) {
    std::string tok;
    while (pos < len && s[pos] != ';' && s[pos] != ' ' && s[pos] != '\t') {
        if (s[pos] == '\r' || s[pos] == '\n') break; // stop at folding, caller will handle
        tok.push_back(s[pos++]);
    }
    return tok;
}

std::pair<std::string, std::string> parse_tag_value(const std::string& s, size_t& pos, size_t len) {
    skip_ws(s, pos, len);
    if (pos >= len || s[pos] == ';') {
        ++pos;
        return {};
    }
    // Tag name
    std::string tag;
    while (pos < len && s[pos] != '=' && s[pos] != ';' && s[pos] != ' ' && s[pos] != '\t') {
        tag.push_back(static_cast<char>(std::tolower(s[pos++])));
    }
    if (pos >= len) return {};
    // Skip whitespace before '='
    while (pos < len && (s[pos] == ' ' || s[pos] == '\t')) ++pos;
    if (pos < len && s[pos] == '=') ++pos; else return {};
    while (pos < len && (s[pos] == ' ' || s[pos] == '\t')) ++pos;

    // Value (may be folded if ends with CRLF followed by whitespace)
    std::string value;
    while (pos < len) {
        if (s[pos] == '\r' && pos + 1 < len && s[pos + 1] == '\n') {
            // Check if next line is continuation (starts with whitespace)
            size_t next = pos + 2;
            if (next < len && (s[next] == ' ' || s[next] == '\t')) {
                pos = next;
                while (pos < len && (s[pos] == ' ' || s[pos] == '\t')) ++pos;
                continue;
            } else {
                break;
            }
        }
        if (s[pos] == ';') break; // tag delimiter
        value.push_back(s[pos++]);
    }
    // Trim trailing whitespace
    while (!value.empty() && (value.back() == ' ' || value.back() == '\t' || value.back() == '\r' || value.back() == '\n'))
        value.pop_back();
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
        if (tv.first == "v") continue; // version, ignore
        else if (tv.first == "a") sig.algorithm = tv.second;
        else if (tv.first == "b") sig.signature = tv.second;
        else if (tv.first == "bh") sig.body_hash = tv.second;
        else if (tv.first == "c") sig.canonicalization = tv.second;
        else if (tv.first == "d") sig.domain = tv.second;
        else if (tv.first == "s") sig.selector = tv.second;
        else if (tv.first == "i") sig.identity = tv.second;
        else if (tv.first == "h") {
            // Signed headers are colon-separated
            std::string hdr;
            for (char c : tv.second) {
                if (c == ':') {
                    if (!hdr.empty()) {
                        sig.signed_headers.push_back(hdr);
                        hdr.clear();
                    }
                } else if (c != ' ' && c != '\t') {
                    hdr.push_back(static_cast<char>(std::tolower(c)));
                }
            }
            if (!hdr.empty()) sig.signed_headers.push_back(hdr);
        }
        // Skip semicolon if present
        skip_ws(header_value, pos, len);
        if (pos < len && header_value[pos] == ';') ++pos;
    }

    return sig;
}

} // namespace mailguard