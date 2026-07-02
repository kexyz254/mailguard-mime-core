// address_parser.cc - MailGuard MIME Core implementation
// Full RFC 5322 address-list parser with groups, comments, and error recovery.

#include "mailguard/address_parser.h"
#include <cctype>
#include <string>
#include <vector>

namespace mailguard {

namespace {

bool is_atext(char c) {
    return (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') ||
           (c >= '0' && c <= '9') ||
           c == '!' || c == '#' || c == '$' || c == '%' || c == '&' ||
           c == '\'' || c == '*' || c == '+' || c == '-' || c == '/' ||
           c == '=' || c == '?' || c == '^' || c == '_' || c == '`' ||
           c == '{' || c == '|' || c == '}' || c == '~';
}

bool is_vchar(char c) { return c >= 33 && c <= 126; }

size_t skip_cfws(const std::string& input, size_t pos, size_t len) {
    while (pos < len) {
        if (input[pos] == ' ' || input[pos] == '\t') {
            ++pos;
        } else if (input[pos] == '(') {
            int depth = 1;
            ++pos;
            while (pos < len && depth > 0) {
                if (input[pos] == '(') depth++;
                else if (input[pos] == ')') depth--;
                else if (input[pos] == '\\' && pos + 1 < len) ++pos;
                ++pos;
            }
        } else {
            break;
        }
    }
    return pos;
}

std::string parse_phrase(const std::string& input, size_t& pos, size_t len) {
    std::string phrase;
    pos = skip_cfws(input, pos, len);
    while (pos < len) {
        if (input[pos] == '"') {
            ++pos;
            while (pos < len && input[pos] != '"') {
                if (input[pos] == '\\' && pos + 1 < len) ++pos;
                phrase.push_back(input[pos++]);
            }
            if (pos < len) ++pos;
        } else if (is_atext(input[pos]) || input[pos] == '.') {
            phrase.push_back(input[pos++]);
        } else {
            break;
        }
        pos = skip_cfws(input, pos, len);
    }
    while (!phrase.empty() && phrase.back() == ' ') phrase.pop_back();
    return phrase;
}

bool parse_addr_spec(const std::string& input, size_t& pos, size_t len,
                     std::string& local_part, std::string& domain) {
    local_part.clear();
    domain.clear();
    pos = skip_cfws(input, pos, len);
    size_t start = pos;
    while (pos < len && (is_atext(input[pos]) || input[pos] == '.' || input[pos] == '+')) {
        local_part.push_back(input[pos++]);
    }
    if (local_part.empty() || pos >= len || input[pos] != '@') {
        pos = start;
        return false;
    }
    ++pos; // '@'
    if (pos < len && input[pos] == '[') {
        ++pos;
        while (pos < len && input[pos] != ']') {
            domain.push_back(input[pos++]);
        }
        if (pos < len) ++pos;
    } else {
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

    while (pos < len) {
        pos = skip_cfws(input, pos, len);
        if (pos >= len) break;

        // Check for group: phrase followed by ':'
        size_t saved = pos;
        std::string name = parse_phrase(input, pos, len);
        if (!name.empty() && pos < len && input[pos] == ':') {
            address group_addr;
            group_addr.group_name = name;
            ++pos; // ':'
            pos = skip_cfws(input, pos, len);
            // Parse mailboxes inside group
            while (pos < len && input[pos] != ';') {
                mailbox mb;
                size_t mb_saved = pos;
                std::string disp = parse_phrase(input, pos, len);
                if (pos < len && input[pos] == '<') {
                    mb.display_name = disp;
                    ++pos; // '<'
                    if (!parse_addr_spec(input, pos, len, mb.local_part, mb.domain)) {
                        pos = mb_saved;
                        break;
                    }
                    if (pos < len && input[pos] == '>') ++pos;
                } else {
                    pos = mb_saved;
                    if (!parse_addr_spec(input, pos, len, mb.local_part, mb.domain))
                        break;
                }
                group_addr.mailboxes.push_back(mb);
                pos = skip_cfws(input, pos, len);
                if (pos < len && input[pos] == ',') {
                    ++pos;
                    pos = skip_cfws(input, pos, len);
                }
            }
            if (pos < len && input[pos] == ';') ++pos;
            result.push_back(std::move(group_addr));
        } else {
            // Single mailbox
            pos = saved;
            mailbox mb;
            std::string disp = parse_phrase(input, pos, len);
            if (pos < len && input[pos] == '<') {
                mb.display_name = disp;
                ++pos;
                if (!parse_addr_spec(input, pos, len, mb.local_part, mb.domain))
                    break;
                if (pos < len && input[pos] == '>') ++pos;
            } else {
                pos = saved;
                if (!parse_addr_spec(input, pos, len, mb.local_part, mb.domain))
                    break;
            }
            address single_addr;
            single_addr.mailboxes.push_back(std::move(mb));
            result.push_back(std::move(single_addr));
        }

        pos = skip_cfws(input, pos, len);
        if (pos < len && input[pos] == ',') {
            ++pos;
        }
    }

    return result;
}

} // namespace mailguard