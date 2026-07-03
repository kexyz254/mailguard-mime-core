// smtp_command_parser.h – Full SMTP command/response parser
#ifndef MAILGUARD_SMTP_COMMAND_PARSER_H
#define MAILGUARD_SMTP_COMMAND_PARSER_H
#include <string>
#include <vector>
#include <optional>
namespace mailguard {
struct smtp_response {
    int code;
    std::vector<std::string> lines;
    bool is_multiline;
};
struct smtp_mail_from {
    std::string address;
    std::vector<std::string> parameters;
};
struct smtp_rcpt_to {
    std::string address;
    std::vector<std::string> parameters;
};
enum class smtp_command_type { HELO, EHLO, MAIL, RCPT, DATA, QUIT, RSET, VRFY, EXPN, HELP, NOOP, AUTH, STARTTLS, UNKNOWN };
struct smtp_command {
    smtp_command_type type;
    std::string verb;
    std::string argument;
    std::optional<smtp_mail_from> mail_from;
    std::optional<smtp_rcpt_to> rcpt_to;
};
smtp_command parse_smtp_command(const std::string& line);
smtp_response parse_smtp_response(const std::string& line);
}
#endif
