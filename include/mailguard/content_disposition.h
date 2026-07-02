// content_disposition.h - MailGuard MIME Core
// Parses Content-Disposition header values (RFC 2183).

#ifndef MAILGUARD_CONTENT_DISPOSITION_H
#define MAILGUARD_CONTENT_DISPOSITION_H

#include <string>
#include <vector>
#include <utility>

namespace mailguard {

enum class disposition_type {
    INLINE,
    ATTACHMENT,
    UNKNOWN
};

struct content_disposition {
    disposition_type type;
    std::vector<std::pair<std::string, std::string>> params;
};

content_disposition parse_content_disposition(const std::string& header_value);

} // namespace mailguard

#endif // MAILGUARD_CONTENT_DISPOSITION_H