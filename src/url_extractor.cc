// url_extractor.cc - MailGuard MIME Core implementation
// Robust URL extractor supporting http, https, ftp, mailto, and percent-decoding.

#include "mailguard/url_extractor.h"
#include <cctype>
#include <cstring>
#include <string>
#include <vector>

namespace mailguard {

namespace {

bool is_scheme_char(char c) {
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') ||
           (c >= '0' && c <= '9') || c == '+' || c == '-' || c == '.';
}

std::string decode_percent(const std::string& input) {
    std::string out;
    for (size_t i = 0; i < input.size(); ++i) {
        if (input[i] == '%' && i + 2 < input.size() &&
            std::isxdigit(static_cast<unsigned char>(input[i+1])) &&
            std::isxdigit(static_cast<unsigned char>(input[i+2]))) {
            int hi = input[i+1] <= '9' ? input[i+1] - '0' : (std::tolower(input[i+1]) - 'a' + 10);
            int lo = input[i+2] <= '9' ? input[i+2] - '0' : (std::tolower(input[i+2]) - 'a' + 10);
            out.push_back(static_cast<char>((hi << 4) | lo));
            i += 2;
        } else {
            out.push_back(input[i]);
        }
    }
    return out;
}

} // anonymous namespace

std::vector<std::string> extract_urls(const std::string& text) {
    std::vector<std::string> urls;
    const char* data = text.data();
    size_t len = text.size();
    size_t i = 0;

    while (i < len) {
        // Detect scheme
        if (i + 7 < len && std::strncmp(data + i, "http://", 7) == 0) {
            size_t start = i;
            i += 7; // skip scheme
            while (i < len && data[i] > 32 && data[i] != '"' && data[i] != '\'' &&
                   data[i] != '<' && data[i] != '>' && data[i] != ']' &&
                   data[i] != ')' && data[i] != '}' && data[i] != '|') {
                if (data[i] == '\\' && i + 1 < len) ++i; // skip escaped
                ++i;
            }
            std::string url(data + start, i - start);
            urls.push_back(decode_percent(url));
        } else if (i + 8 < len && std::strncmp(data + i, "https://", 8) == 0) {
            size_t start = i;
            i += 8;
            while (i < len && data[i] > 32 && data[i] != '"' && data[i] != '\'' &&
                   data[i] != '<' && data[i] != '>' && data[i] != ']' &&
                   data[i] != ')' && data[i] != '}' && data[i] != '|') {
                if (data[i] == '\\' && i + 1 < len) ++i;
                ++i;
            }
            std::string url(data + start, i - start);
            urls.push_back(decode_percent(url));
        } else if (i + 6 < len && std::strncmp(data + i, "ftp://", 6) == 0) {
            size_t start = i;
            i += 6;
            while (i < len && data[i] > 32 && data[i] != '"' && data[i] != '\'' &&
                   data[i] != '<' && data[i] != '>' && data[i] != ']' &&
                   data[i] != ')' && data[i] != '}' && data[i] != '|') {
                ++i;
            }
            urls.push_back(std::string(data + start, i - start));
        } else if (i + 7 < len && std::strncmp(data + i, "mailto:", 7) == 0) {
            size_t start = i;
            i += 7;
            while (i < len && data[i] > 32 && data[i] != '"' && data[i] != '\'' &&
                   data[i] != '<' && data[i] != '>' && data[i] != ']' &&
                   data[i] != ')' && data[i] != '}' && data[i] != '|') {
                ++i;
            }
            urls.push_back(std::string(data + start, i - start));
        } else {
            ++i;
        }
    }
    return urls;
}

} // namespace mailguard