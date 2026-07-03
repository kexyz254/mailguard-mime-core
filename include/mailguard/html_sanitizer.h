// html_sanitizer.h – Strips dangerous HTML elements and attributes
#ifndef MAILGUARD_HTML_SANITIZER_H
#define MAILGUARD_HTML_SANITIZER_H
#include <string>
#include <vector>
#include <set>

namespace mailguard {

struct html_sanitizer_config {
    std::set<std::string> allowed_tags;
    std::set<std::string> allowed_attributes;
};

std::string sanitize_html(const std::string& html,
                          const html_sanitizer_config& cfg = {});

} // namespace mailguard
#endif
