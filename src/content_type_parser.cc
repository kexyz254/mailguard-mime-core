// content_type_parser.cc
#include "mailguard/content_type_parser.h"
#include "mailguard/header_params.h"
#include "mailguard/rfc2231_parameter_parser.h"
#include <algorithm>
#include <cctype>
#include <string>

namespace mailguard {
content_type_info parse_content_type(const std::string& header) {
    content_type_info info;
    std::string lower;
    size_t pos = 0;
    while (pos < header.size() && header[pos] != ';' && header[pos] != ' ') {
        lower.push_back(static_cast<char>(std::tolower(header[pos++])));
    }
    size_t slash = lower.find('/');
    if (slash != std::string::npos) {
        info.media_type = lower.substr(0, slash);
        info.subtype = lower.substr(slash + 1);
    } else {
        info.media_type = lower;
    }
    auto raw_params = parse_header_params(header);
    info.params = combine_rfc2231_params(raw_params);
    return info;
}
}
