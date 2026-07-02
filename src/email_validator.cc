// email_validator.cc – RFC 5321/5322 email address validation
#include "mailguard/email_validator.h"
#include <cctype>
#include <string>
#include <vector>

namespace mailguard {

namespace {

enum class state { LOCAL, AT, DOMAIN, DOMAIN_LITERAL, END };

bool is_atext(char c) {
    return (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') ||
           (c >= '0' && c <= '9') || c == '!' || c == '#' || c == '$' || c == '%' ||
           c == '&' || c == '\'' || c == '*' || c == '+' || c == '-' || c == '/' ||
           c == '=' || c == '?' || c == '^' || c == '_' || c == '`' || c == '{' ||
           c == '|' || c == '}' || c == '~';
}

bool is_domain_char(char c) {
    return std::isalnum(c) || c == '-' || c == '.';
}

} // anonymous namespace

std::vector<validation_error> validate_email_address(const std::string& addr) {
    std::vector<validation_error> errors;

    if (addr.empty()) {
        errors.push_back({0, "Address is empty"});
        return errors;
    }

    // Trim leading/trailing whitespace
    std::string trimmed = addr;
    while (!trimmed.empty() && std::isspace(trimmed.front())) trimmed.erase(trimmed.begin());
    while (!trimmed.empty() && std::isspace(trimmed.back())) trimmed.pop_back();

    if (trimmed.empty()) {
        errors.push_back({0, "Address is empty after trimming"});
        return errors;
    }

    // Check for angle brackets
    bool has_angle = false;
    std::string addr_only = trimmed;
    if (trimmed.front() == '<' && trimmed.back() == '>') {
        has_angle = true;
        addr_only = trimmed.substr(1, trimmed.size() - 2);
        if (addr_only.empty()) {
            errors.push_back({0, "Empty address inside angle brackets"});
            return errors;
        }
    }

    state st = state::LOCAL;
    size_t local_start = 0;
    size_t local_len = 0;
    size_t domain_start = 0;
    size_t domain_len = 0;
    size_t at_pos = 0;
    bool quoted = false;
    int comment_depth = 0;

    for (size_t i = 0; i < addr_only.size(); ++i) {
        char c = addr_only[i];

        // Handle comments
        if (c == '(') {
            comment_depth++;
            continue;
        }
        if (c == ')') {
            if (comment_depth > 0) comment_depth--;
            continue;
        }
        if (comment_depth > 0) continue;

        // Handle quoted strings
        if (c == '"') {
            if (st == state::LOCAL) {
                quoted = !quoted;
                continue;
            } else {
                errors.push_back({i, "Quoted string not allowed in domain"});
                return errors;
            }
        }
        if (quoted) {
            if (c == '\r' || c == '\n') {
                errors.push_back({i, "CR/LF inside quoted string"});
                return errors;
            }
            continue;
        }

        // State transitions
        if (c == '@') {
            if (st != state::LOCAL) {
                errors.push_back({i, "Multiple '@' signs"});
                return errors;
            }
            at_pos = i;
            st = state::DOMAIN;
            local_len = i - local_start;
            domain_start = i + 1;
            continue;
        }

        if (st == state::LOCAL) {
            if (c == '.' && i == local_start) {
                errors.push_back({i, "Local part starts with dot"});
                return errors;
            }
            if (c == '.' && i + 1 < addr_only.size() && addr_only[i+1] == '.') {
                errors.push_back({i, "Consecutive dots in local part"});
                return errors;
            }
            if (!is_atext(c) && c != '.') {
                errors.push_back({i, "Invalid character in local part"});
                return errors;
            }
        } else if (st == state::DOMAIN) {
            if (c == '[') {
                if (i != domain_start) {
                    errors.push_back({i, "Domain literal must start with '[' immediately after '@'"});
                    return errors;
                }
                st = state::DOMAIN_LITERAL;
                continue;
            }
            if (!is_domain_char(c)) {
                errors.push_back({i, "Invalid character in domain"});
                return errors;
            }
            if (c == '.' && i == domain_start) {
                errors.push_back({i, "Domain starts with dot"});
                return errors;
            }
            if (c == '.' && i + 1 < addr_only.size() && addr_only[i+1] == '.') {
                errors.push_back({i, "Consecutive dots in domain"});
                return errors;
            }
        } else if (st == state::DOMAIN_LITERAL) {
            if (c == ']') {
                st = state::END;
                domain_len = i - domain_start + 1;
                continue;
            }
            if (!std::isalnum(c) && c != '.' && c != ':' && c != '-') {
                errors.push_back({i, "Invalid character in domain literal"});
                return errors;
            }
        }
    }

    // Check length limits
    if (st == state::LOCAL) {
        errors.push_back({addr_only.size(), "Missing '@' sign"});
        return errors;
    }

    if (st == state::DOMAIN) {
        domain_len = addr_only.size() - domain_start;
    }

    std::string local_part = addr_only.substr(local_start, local_len);
    std::string domain_part = addr_only.substr(domain_start, domain_len);

    if (local_part.empty()) {
        errors.push_back({0, "Local part is empty"});
        return errors;
    }
    if (domain_part.empty()) {
        errors.push_back({at_pos+1, "Domain is empty"});
        return errors;
    }

    if (local_part.size() > 64) {
        errors.push_back({0, "Local part exceeds 64 characters"});
    }
    if (domain_part.size() > 255) {
        errors.push_back({domain_start, "Domain exceeds 255 characters"});
    }
    if (addr_only.size() > 254) {
        errors.push_back({0, "Address exceeds 254 characters"});
    }

    // Check domain has at least one dot (unless domain literal)
    if (st != state::DOMAIN_LITERAL && domain_part.find('.') == std::string::npos) {
        errors.push_back({domain_start, "Domain lacks a dot (must be fully qualified)"});
    }

    // Check no trailing dot in local part
    if (local_part.back() == '.') {
        errors.push_back({local_start + local_len - 1, "Local part ends with dot"});
    }
    if (!domain_part.empty() && domain_part.back() == '.') {
        errors.push_back({domain_start + domain_len - 1, "Domain ends with dot"});
    }

    return errors;
}

} // namespace mailguard