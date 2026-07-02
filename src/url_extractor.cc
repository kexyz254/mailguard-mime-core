// url_extractor.cc - MailGuard MIME Core implementation
// Simple regex-free URL extractor for plain text.

#include "mailguard/url_extractor.h"
#include <string>
#include <vector>
#include <cctype>

namespace mailguard {

std::vector<std::string> extract_urls(const std::string& text) {
    std::vector<std::string> urls;
    const char* data = text.data();
    size_t len = text.size();
    size_t i = 0;

    while (i < len) {
        // Look for "http://" or "https://"
        if (i + 7 < len && (strncmp(data + i, "http://", 7) == 0 ||
                            strncmp(data + i, "https://", 8) == 0)) {
            size_t start = i;
            // Find the end of the URL (whitespace, control char, or certain punctuation)
            while (i < len && data[i] > 32 && data[i] != '"' && data[i] != '\'' &&
                   data[i] != '<' && data[i] != '>' && data[i] != ']' &&
                   data[i] != ')') {
                ++i;
            }
            urls.push_back(text.substr(start, i - start));
        } else {
            ++i;
        }
    }
    return urls;
}

} // namespace mailguard