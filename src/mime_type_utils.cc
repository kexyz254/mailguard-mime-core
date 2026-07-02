// mime_type_utils.cc - MailGuard MIME Core implementation
// MIME type normalisation helpers.

#include "mailguard/mime_type_utils.h"
#include <algorithm>
#include <cctype>
#include <string>

namespace mailguard {

std::string normalise_mime_type(const std::string& content_type) {
    std::string result;
    size_t i = 0;
    // Skip leading whitespace
    while (i < content_type.size() && (content_type[i] == ' ' || content_type[i] == '\t')) ++i;
    // Copy type/subtype until ';', whitespace, or end
    while (i < content_type.size() && content_type[i] != ';' && content_type[i] != ' ' && content_type[i] != '\t') {
        result.push_back(static_cast<char>(std::tolower(content_type[i])));
        ++i;
    }
    // Strip trailing whitespace (if any)
    while (!result.empty() && (result.back() == ' ' || result.back() == '\t'))
        result.pop_back();
    return result;
}

bool is_multipart_type(const std::string& content_type) {
    std::string norm = normalise_mime_type(content_type);
    return norm.compare(0, 10, "multipart/") == 0;
}

} // namespace mailguard