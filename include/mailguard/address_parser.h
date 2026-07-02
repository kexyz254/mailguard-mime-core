// address_parser.h - MailGuard MIME Core
// Parses RFC 5322 address lists (From, To, Cc, etc.).

#ifndef MAILGUARD_ADDRESS_PARSER_H
#define MAILGUARD_ADDRESS_PARSER_H

#include <string>
#include <vector>

namespace mailguard {

struct mailbox {
    std::string display_name;
    std::string local_part;
    std::string domain;
};

struct address {
    std::string group_name; // empty if not a group
    std::vector<mailbox> mailboxes;
};

std::vector<address> parse_address_list(const std::string& input);

} // namespace mailguard

#endif // MAILGUARD_ADDRESS_PARSER_H