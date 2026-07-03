// content_type_parser.h – Convenience wrapper for Content-Type
#ifndef MAILGUARD_CONTENT_TYPE_PARSER_H
#define MAILGUARD_CONTENT_TYPE_PARSER_H
#include <string>
#include <vector>
#include <utility>

namespace mailguard {
struct content_type_info {
    std::string media_type;
    std::string subtype;
    std::vector<std::pair<std::string, std::string>> params;
};
content_type_info parse_content_type(const std::string& header);
}
#endif
