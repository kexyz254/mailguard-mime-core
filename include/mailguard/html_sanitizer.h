// html_sanitizer.h – Strips dangerous HTML elements and attributes
#ifndef MAILGUARD_HTML_SANITIZER_H
#define MAILGUARD_HTML_SANITIZER_H
#include <string>
#include <vector>
#include <set>
namespace mailguard {
struct sanitizer_config {
    std::set<std::string> allowed_tags;
    std::set<std::string> allowed_attributes;
    bool remove_unknown_tags;
    bool remove_comments;
};
std::string sanitize_html(const std::string& html, const sanitizer_config& config = sanitizer_config{});
}
#endif