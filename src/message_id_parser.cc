// message_id_parser.cc - MailGuard MIME Core implementation
// Extracts the message identifier from a Message-ID header.

#include "mailguard/message_id_parser.h"
#include <cctype>
#include <string>
#include <optional>

namespace mailguard {

std::optional<message_id> parse_message_id(const std::string& header_value) {
    size_t start = header_value.find('<');
    if (start == std::string::npos) return std::nullopt;
    size_t end = header_value.find('>', start + 1);
    if (end == std::string::npos) return std::nullopt;

    std::string addr = header_value.substr(start + 1, end - start - 1);
    size_t at = addr.find('@');
    if (at == std::string::npos) return std::nullopt;

    message_id mid;
    mid.id = addr.substr(0, at);
    mid.domain = addr.substr(at + 1);

    // Trim whitespace (shouldn't be any, but be safe)
    auto trim = [](std::string& s) {
        while (!s.empty() && std::isspace(s.front())) s.erase(s.begin());
        while (!s.empty() && std::isspace(s.back())) s.pop_back();
    };
    trim(mid.id);
    trim(mid.domain);

    if (mid.id.empty() || mid.domain.empty()) return std::nullopt;
    return mid;
}

} // namespace mailguard