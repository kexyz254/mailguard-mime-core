// url_extractor.cc - Comprehensive URL extractor.

#include "mailguard/url_extractor.h"
#include <cctype>
#include <cstring>
#include <string>
#include <vector>

namespace mailguard {

namespace {

bool is_url_terminator(char c) {
    return c <= 32 || c == '"' || c == '\'' || c == '<' || c == '>' || c == ']' ||
           c == ')' || c == '}' || c == '|' || c == '\\' || c == ',' || c == ';';
}

std::string percent_decode(const std::string& s) {
    std::string out;
    for (size_t i = 0; i < s.size(); ++i) {
        if (s[i] == '%' && i + 2 < s.size() &&
            std::isxdigit(static_cast<unsigned char>(s[i+1])) &&
            std::isxdigit(static_cast<unsigned char>(s[i+2]))) {
            int hi = s[i+1] <= '9' ? s[i+1]-'0' : std::tolower(s[i+1])-'a'+10;
            int lo = s[i+2] <= '9' ? s[i+2]-'0' : std::tolower(s[i+2])-'a'+10;
            out.push_back(static_cast<char>((hi << 4) | lo));
            i += 2;
        } else {
            out.push_back(s[i]);
        }
    }
    return out;
}

} // namespace

std::vector<std::string> extract_urls(const std::string& text) {
    std::vector<std::string> urls;
    const char* data = text.data();
    size_t len = text.size();
    size_t i = 0;
    while (i < len) {
        if (i + 7 < len && std::strncmp(data + i, "http://", 7) == 0) {
            size_t start = i; i += 7;
            while (i < len && !is_url_terminator(data[i])) ++i;
            urls.push_back(percent_decode(std::string(data + start, i - start)));
        } else if (i + 8 < len && std::strncmp(data + i, "https://", 8) == 0) {
            size_t start = i; i += 8;
            while (i < len && !is_url_terminator(data[i])) ++i;
            urls.push_back(percent_decode(std::string(data + start, i - start)));
        } else if (i + 6 < len && std::strncmp(data + i, "ftp://", 6) == 0) {
            size_t start = i; i += 6;
            while (i < len && !is_url_terminator(data[i])) ++i;
            urls.push_back(std::string(data + start, i - start));
        } else if (i + 7 < len && std::strncmp(data + i, "mailto:", 7) == 0) {
            size_t start = i; i += 7;
            while (i < len && !is_url_terminator(data[i])) ++i;
            urls.push_back(std::string(data + start, i - start));
        } else {
            ++i;
        }
    }
    return urls;
}

} // namespace mailguard