// smtp_conversation_parser.cc – Full SMTP log parser
#include "mailguard/smtp_conversation_parser.h"
#include <cctype>
#include <cstring>
#include <string>
#include <vector>
#include <optional>

namespace mailguard {

namespace {

bool is_crlf(const uint8_t* p, const uint8_t* end) {
    return (p + 1 < end && p[0] == '\r' && p[1] == '\n');
}

const uint8_t* skip_line_ending(const uint8_t* p, const uint8_t* end) {
    if (is_crlf(p, end)) return p + 2;
    if (p < end && *p == '\n') return p + 1;
    if (p < end && *p == '\r') return p + 1;
    return p; // no line ending found
}

smtp_command classify_command(const std::string& cmd) {
    if (cmd.size() < 4) return smtp_command::UNKNOWN;
    std::string upper;
    for (char c : cmd) upper.push_back(static_cast<char>(std::toupper(c)));
    if (upper == "HELO") return smtp_command::HELO;
    if (upper == "EHLO") return smtp_command::EHLO;
    if (upper == "MAIL" || upper.find("MAIL FROM:") == 0) return smtp_command::MAIL;
    if (upper == "RCPT" || upper.find("RCPT TO:") == 0) return smtp_command::RCPT;
    if (upper == "DATA") return smtp_command::DATA;
    if (upper == "QUIT") return smtp_command::QUIT;
    if (upper == "RSET") return smtp_command::RSET;
    if (upper == "VRFY") return smtp_command::VRFY;
    if (upper == "EXPN") return smtp_command::EXPN;
    if (upper == "HELP") return smtp_command::HELP;
    if (upper == "NOOP") return smtp_command::NOOP;
    if (upper.find("AUTH") == 0) return smtp_command::AUTH;
    if (upper == "STARTTLS") return smtp_command::STARTTLS;
    return smtp_command::UNKNOWN;
}

bool parse_server_line(const std::string& line, int& code, std::string& rest) {
    if (line.size() < 3) return false;
    if (!std::isdigit(line[0]) || !std::isdigit(line[1]) || !std::isdigit(line[2])) return false;
    code = (line[0]-'0')*100 + (line[1]-'0')*10 + (line[2]-'0');
    rest = line.substr(3);
    if (!rest.empty() && rest[0] == ' ' || rest[0] == '-') rest = rest.substr(1);
    return true;
}

bool parse_client_command(const std::string& line, std::string& cmd, std::string& args) {
    size_t space = line.find(' ');
    if (space == std::string::npos) {
        cmd = line;
        args.clear();
    } else {
        cmd = line.substr(0, space);
        args = line.substr(space + 1);
    }
    return !cmd.empty();
}

} // anonymous namespace

smtp_conversation parse_smtp_conversation(const uint8_t* data, size_t size) {
    smtp_conversation conv;
    const uint8_t* p = data;
    const uint8_t* end = p + size;

    smtp_transaction current_txn;
    bool in_data = false;
    std::string data_buffer;

    while (p < end) {
        // Find end of line
        const uint8_t* line_start = p;
        while (p < end && *p != '\r' && *p != '\n') ++p;
        const uint8_t* line_end = p;
        p = skip_line_ending(p, end);

        std::string line_str(reinterpret_cast<const char*>(line_start), line_end - line_start);
        if (line_str.empty()) continue;

        smtp_line entry;
        entry.content = line_str;

        // Determine if server or client
        if (std::isdigit(line_str[0]) && std::isdigit(line_str[1]) && std::isdigit(line_str[2])) {
            entry.is_server = true;
            parse_server_line(line_str, entry.code, entry.content);
            entry.command = smtp_command::UNKNOWN;

            // If we are in DATA mode and server sends 354, we don't change state yet
            if (in_data && entry.code == 354) {
                // Continue collecting data
            } else if (in_data) {
                // End of DATA response
                in_data = false;
                current_txn.raw_data = data_buffer;
                current_txn.completed = true;
                conv.transactions.push_back(current_txn);
                current_txn = smtp_transaction{};
                data_buffer.clear();
            }
        } else {
            entry.is_server = false;
            entry.code = 0;
            std::string cmd, args;
            parse_client_command(line_str, cmd, args);
            entry.command = classify_command(cmd);

            if (entry.command == smtp_command::HELO || entry.command == smtp_command::EHLO) {
                current_txn.helo_domain = args;
            } else if (entry.command == smtp_command::MAIL) {
                // Extract from "MAIL FROM:<...>"
                size_t start = args.find('<');
                size_t end_pos = args.find('>');
                if (start != std::string::npos && end_pos != std::string::npos) {
                    current_txn.mail_from = args.substr(start+1, end_pos - start - 1);
                }
            } else if (entry.command == smtp_command::RCPT) {
                size_t start = args.find('<');
                size_t end_pos = args.find('>');
                if (start != std::string::npos && end_pos != std::string::npos) {
                    current_txn.rcpt_to.push_back(args.substr(start+1, end_pos - start - 1));
                }
            } else if (entry.command == smtp_command::DATA) {
                in_data = true;
                data_buffer.clear();
            } else if (entry.command == smtp_command::QUIT || entry.command == smtp_command::RSET) {
                if (in_data) {
                    current_txn.raw_data = data_buffer;
                    current_txn.completed = false;
                    conv.transactions.push_back(current_txn);
                    current_txn = smtp_transaction{};
                    data_buffer.clear();
                    in_data = false;
                }
            }
        }

        conv.lines.push_back(entry);

        // If in data mode, accumulate the line into data_buffer
        if (in_data && !entry.is_server) {
            if (!data_buffer.empty()) data_buffer += "\r\n";
            data_buffer += entry.content;
        }
    }

    // Handle any unfinished transaction
    if (in_data || !current_txn.helo_domain.empty() || !current_txn.mail_from.empty()) {
        current_txn.raw_data = data_buffer;
        conv.transactions.push_back(current_txn);
    }

    return conv;
}

} // namespace mailguard