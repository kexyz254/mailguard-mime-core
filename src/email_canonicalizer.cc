#include "mailguard/email_canonicalizer.h"
#include <algorithm>
#include <cctype>
#include <string>
namespace mailguard {
namespace {
std::string lower(const std::string& s) {
    std::string r = s;
    for (char& c : r) c = static_cast<char>(std::tolower(c));
    return r;
}
std::string remove_dots(const std::string& s) {
    std::string r;
    for (char c : s) if (c != '.') r.push_back(c);
    return r;
}
std::string strip_comments(const std::string& s) {
    std::string r;
    int depth = 0;
    for (char c : s) {
        if (c == '(') depth++;
        else if (c == ')') { if (depth > 0) depth--; }
        else if (depth == 0) r.push_back(c);
    }
    return r;
}
std::string trim(const std::string& s) {
    size_t start = 0, end = s.size();
    while (start < end && std::isspace(s[start])) start++;
    while (end > start && std::isspace(s[end-1])) end--;
    return s.substr(start, end - start);
}
}
std::string canonicalize_email(const std::string& addr) {
    std::string a = strip_comments(addr);
    a = trim(a);
    if (a.empty()) return a;
    // Remove display name if present
    size_t lt = a.find('<');
    size_t gt = a.find('>');
    if (lt != std::string::npos && gt != std::string::npos && gt > lt) {
        a = a.substr(lt + 1, gt - lt - 1);
    } else {
        // Remove any quoted display name before the address
        size_t last_quote = a.rfind('"');
        if (last_quote != std::string::npos) {
            size_t space_after = a.find(' ', last_quote);
            if (space_after != std::string::npos) a = a.substr(space_after + 1);
        }
    }
    a = trim(a);
    size_t at = a.find('@');
    if (at == std::string::npos) return lower(a);
    std::string local = a.substr(0, at);
    std::string domain = a.substr(at + 1);
    // Gmail-specific canonicalization
    bool is_gmail = (lower(domain) == "gmail.com" || lower(domain) == "googlemail.com");
    if (is_gmail) {
        domain = "gmail.com";
        // Remove all dots
        local = remove_dots(local);
        // Remove everything after '+'
        size_t plus = local.find('+');
        if (plus != std::string::npos) local = local.substr(0, plus);
    }
    return lower(local) + "@" + lower(domain);
}
bool emails_equivalent(const std::string& a, const std::string& b) {
    return canonicalize_email(a) == canonicalize_email(b);
}
}
