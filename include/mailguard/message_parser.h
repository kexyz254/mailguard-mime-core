// message_parser.h - MailGuard MIME Core
// Top-level RFC 5322/MIME message parser.

#ifndef MAILGUARD_MESSAGE_PARSER_H
#define MAILGUARD_MESSAGE_PARSER_H

#include "mailguard/byte_view.h"
#include "mailguard/rfc822_header.h"
#include "mailguard/multipart_parser.h"
#include <string>
#include <vector>
#include <memory>

namespace mailguard {

struct parsed_message {
    std::vector<rfc822_header> headers;
    mime_part root_part;       // the top-level MIME part (may be multipart)
};

parsed_message parse_message(byte_view input);

} // namespace mailguard

#endif // MAILGUARD_MESSAGE_PARSER_H