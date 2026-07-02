// message_id_parser.h - MailGuard MIME Core
// Parses Message-ID headers (e.g., <unique@domain>).

#ifndef MAILGUARD_MESSAGE_ID_PARSER_H
#define MAILGUARD_MESSAGE_ID_PARSER_H

#include <string>
#include <optional>

namespace mailguard {

struct message_id {
    std::string id;      // local part
    std::string domain;  // right-hand side
};

std::optional<message_id> parse_message_id(const std::string& header_value);

} // namespace mailguard

#endif // MAILGUARD_MESSAGE_ID_PARSER_H