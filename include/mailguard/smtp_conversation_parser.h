// smtp_conversation_parser.h – Parses SMTP session logs for security analysis
#ifndef MAILGUARD_SMTP_CONVERSATION_PARSER_H
#define MAILGUARD_SMTP_CONVERSATION_PARSER_H

#include <string>
#include <vector>
#include <optional>
#include <cstdint>

namespace mailguard {

enum class smtp_command { HELO, EHLO, MAIL, RCPT, DATA, QUIT, RSET, VRFY, EXPN, HELP, NOOP, AUTH, STARTTLS, UNKNOWN };

struct smtp_line {
    bool is_server;      // true if server response, false if client command
    int code;            // 0 for client commands, 3-digit for server
    std::string content; // the full line content
    smtp_command command;
};

struct smtp_transaction {
    std::string helo_domain;
    std::string mail_from;
    std::vector<std::string> rcpt_to;
    std::string raw_data;      // the DATA payload
    bool completed;
};

struct smtp_conversation {
    std::vector<smtp_line> lines;
    std::vector<smtp_transaction> transactions;
};

smtp_conversation parse_smtp_conversation(const uint8_t* data, size_t size);

} // namespace mailguard

#endif