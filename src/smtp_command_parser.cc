#include "mailguard/smtp_command_parser.h"
#include <cctype>
#include <sstream>
#include <algorithm>
namespace mailguard {
namespace {
smtp_command_type classify(const std::string& verb) {
    std::string upper = verb;
    for (char& c : upper) c = static_cast<char>(std::toupper(c));
    if (upper == "HELO") return smtp_command_type::HELO;
    if (upper == "EHLO") return smtp_command_type::EHLO;
    if (upper == "MAIL") return smtp_command_type::MAIL;
    if (upper == "RCPT") return smtp_command_type::RCPT;
    if (upper == "DATA") return smtp_command_type::DATA;
    if (upper == "QUIT") return smtp_command_type::QUIT;
    if (upper == "RSET") return smtp_command_type::RSET;
    if (upper == "VRFY") return smtp_command_type::VRFY;
    if (upper == "EXPN") return smtp_command_type::EXPN;
    if (upper == "HELP") return smtp_command_type::HELP;
    if (upper == "NOOP") return smtp_command_type::NOOP;
    if (upper == "AUTH") return smtp_command_type::AUTH;
    if (upper == "STARTTLS") return smtp_command_type::STARTTLS;
    return smtp_command_type::UNKNOWN;
}
std::string extract_bracket(const std::string& s) {
    size_t start = s.find('<');
    size_t end = s.find('>');
    if (start != std::string::npos && end != std::string::npos && end > start)
        return s.substr(start + 1, end - start - 1);
    return s;
}
}
smtp_command parse_smtp_command(const std::string& line) {
    smtp_command cmd;
    size_t space = line.find(' ');
    if (space == std::string::npos) {
        cmd.verb = line;
        cmd.argument = "";
    } else {
        cmd.verb = line.substr(0, space);
        cmd.argument = line.substr(space + 1);
    }
    cmd.type = classify(cmd.verb);
    if (cmd.type == smtp_command_type::MAIL) {
        smtp_mail_from mf;
        mf.address = extract_bracket(cmd.argument);
        cmd.mail_from = mf;
    } else if (cmd.type == smtp_command_type::RCPT) {
        smtp_rcpt_to rt;
        rt.address = extract_bracket(cmd.argument);
        cmd.rcpt_to = rt;
    }
    return cmd;
}
smtp_response parse_smtp_response(const std::string& line) {
    smtp_response resp;
    if (line.size() < 4) { resp.code = 0; return resp; }
    resp.code = (line[0]-'0')*100 + (line[1]-'0')*10 + (line[2]-'0');
    resp.is_multiline = (line[3] == '-');
    std::string rest = line.substr(4);
    if (!rest.empty() && rest[0] == ' ') rest = rest.substr(1);
    resp.lines.push_back(rest);
    return resp;
}
}
