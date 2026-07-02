// address_parser.cc - MailGuard MIME Core implementation
// Simplified RFC 5322 address-list parser.

#include "mailguard/address_parser.h"
#include <cctype>
#include <string>
#include <vector>

namespace mailguard {

namespace {

bool is_atext(char c) {
    // Printable ASCII except specials
    return (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') ||
           (c >= '0' && c <= '9') ||
           c == '!' || c == '#' || c == '$' || c == '%' || c == '&' ||
           c == '\'' || c == '*' || c == '+' || c == '-' || c == '/' ||
           c == '=' || c == '?' || c == '^' || c == '_' || c == '`' ||
           c == '{' || c == '|' || c == '}' || c == '~';
}

size_t skip_cfws(const std::string& input, size_t pos, size_t len) {
    // Skip spaces, tabs, and comments (parenthesized, possibly nested).
    while (pos < len) {
        if (input[pos] == ' ' || input[pos] == '\t') {
            ++pos;
        } else if (input[pos] == '(') {
            // Skip comment
            int depth = 1;
            ++pos;
            while (pos < len && depth > 0) {
                if (input[pos] == '(') depth++;
                else if (input[pos] == ')') depth--;
                else if (input[pos] == '\\' && pos + 1 < len) ++pos; // quoted pair
                ++pos;
            }
        } else {
            break;
        }
    }
    return pos;
}

std::string parse_display_name(const std::string& input, size_t& pos, size_t len) {
    // Parse a phrase (sequence of atext / quoted-string)
    std::string name;
    pos = skip_cfws(input, pos, len);
    while (pos < len && (is_atext(input[pos]) || input[pos] == '"')) {
        if (input[pos] == '"') {
            // quoted-string
            ++pos;
            while (pos < len && input[pos] != '"') {
                if (input[pos] == '\\' && pos + 1 < len) ++pos;
                name.push_back(input[pos++]);
            }
            if (pos < len) ++pos; // closing quote
        } else {
            name.push_back(input[pos++]);
        }
        pos = skip_cfws(input, pos, len);
    }
    // Remove trailing whitespace
    while (!name.empty() && (name.back() == ' ' || name.back() == '\t'))
        name.pop_back();
    return name;
}

bool parse_addr_spec(const std::string& input, size_t& pos, size_t len,
                     std::string& local_part, std::string& domain) {
    // Expect local-part@domain
    local_part.clear();
    domain.clear();
    pos = skip_cfws(input, pos, len);
    // local-part
    while (pos < len && (is_atext(input[pos]) || input[pos] == '.' || input[pos] == '+')) {
        local_part.push_back(input[pos++]);
    }
    if (local_part.empty()) return false;
    if (pos >= len || input[pos] != '@') return false;
    ++pos; // '@'
    // domain (dot-atom or domain-literal)
    if (pos < len && input[pos] == '[') {
        // domain-literal
        ++pos;
        while (pos < len && input[pos] != ']') {
            domain.push_back(input[pos++]);
        }
        if (pos >= len) return false;
        ++pos; // ']'
    } else {
        // dot-atom
        while (pos < len && (is_atext(input[pos]) || input[pos] == '.')) {
            domain.push_back(input[pos++]);
        }
    }
    return !domain.empty();
}

} // anonymous namespace

std::vector<address> parse_address_list(const std::string& input) {
    std::vector<address> result;
    size_t pos = 0;
    const size_t len = input.size();

    pos = skip_cfws(input, pos, len);

    while (pos < len) {
        address addr;
        // Detect group: display-name followed by ':'
        size_t saved = pos;
        std::string name = parse_display_name(input, pos, len);
        if (pos < len && input[pos] == ':') {
            // It's a group
            addr.group_name = name;
            ++pos; // ':'
            pos = skip_cfws(input, pos, len);
            // Parse list of mailboxes until ';'
            while (pos < len && input[pos] != ';') {
                mailbox mb;
                // Try to parse display-name <addr-spec> or just addr-spec
                size_t save_pos = pos;
                std::string disp = parse_display_name(input, pos, len);
                if (pos < len && input[pos] == '<') {
                    mb.display_name = disp;
                    ++pos; // '<'
                    if (!parse_addr_spec(input, pos, len, mb.local_part, mb.domain))
                        break;
                    if (pos >= len || input[pos] != '>') break;
                    ++pos; // '>'
                } else {
                    // no angle bracket, try just addr-spec from saved position
                    pos = save_pos;
                    if (!parse_addr_spec(input, pos, len, mb.local_part, mb.domain))
                        break;
                }
                addr.mailboxes.push_back(std::move(mb));
                pos = skip_cfws(input, pos, len);
                if (pos < len && input[pos] == ',') {
                    ++pos;
                    pos = skip_cfws(input, pos, len);
                }
            }
            if (pos < len && input[pos] == ';') ++pos;
            result.push_back(std::move(addr));
        } else {
            // Not a group, try single mailbox
            pos = saved; // rewind
            mailbox mb;
            std::string disp = parse_display_name(input, pos, len);
            if (pos < len && input[pos] == '<') {
                mb.display_name = disp;
                ++pos;
                if (!parse_addr_spec(input, pos, len, mb.local_part, mb.domain))
                    break;
                if (pos >= len || input[pos] != '>') break;
                ++pos;
            } else {
                // no angle bracket, try just addr-spec
                pos = saved;
                if (!parse_addr_spec(input, pos, len, mb.local_part, mb.domain))
                    break;
            }
            addr.mailboxes.push_back(std::move(mb));
            result.push_back(std::move(addr));
        }

        pos = skip_cfws(input, pos, len);
        if (pos < len && input[pos] == ',') {
            ++pos;
            pos = skip_cfws(input, pos, len);
        }
    }

    return result;
}

} // namespace mailguard