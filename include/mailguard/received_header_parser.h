// received_header_parser.h - Parses Received headers into structured components.
#ifndef MAILGUARD_RECEIVED_HEADER_PARSER_H
#define MAILGUARD_RECEIVED_HEADER_PARSER_H

#include <string>
#include <optional>

namespace mailguard {

struct received_data {
    std::string from;
    std::string by;
    std::string for_;
    std::string with;
    std::string id;
    std::string via;
    std::string timestamp;
};

std::optional<received_data> parse_received_header(const std::string& header);

} // namespace mailguard

#endif
