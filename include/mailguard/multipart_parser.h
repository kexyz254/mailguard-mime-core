// multipart_parser.h - MailGuard MIME Core
// Recursive MIME multipart message parser.

#ifndef MAILGUARD_MULTIPART_PARSER_H
#define MAILGUARD_MULTIPART_PARSER_H

#include "mailguard/byte_view.h"
#include "mailguard/rfc822_header.h"
#include <string>
#include <vector>
#include <memory>

namespace mailguard {

struct mime_part {
    std::vector<rfc822_header> headers;
    std::vector<uint8_t> body;                 // decoded body content
    std::vector<std::unique_ptr<mime_part>> sub_parts; // for multipart children
    bool is_multipart = false;
    std::string boundary;                      // populated if multipart
};

// Parse a MIME body given its Content-Type boundary string and the raw input
// (everything after the headers). Returns a mime_part with children populated.
mime_part parse_multipart_body(const std::string& boundary, byte_view input);

} // namespace mailguard

#endif // MAILGUARD_MULTIPART_PARSER_H