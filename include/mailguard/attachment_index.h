
// attachment_index.h - MailGuard MIME Core
// Collects attachment metadata from a parsed message.

#ifndef MAILGUARD_ATTACHMENT_INDEX_H
#define MAILGUARD_ATTACHMENT_INDEX_H

#include "mailguard/message_parser.h"
#include <string>
#include <vector>

namespace mailguard {

struct attachment_info {
    std::string filename;
    std::string mime_type;
    size_t size;
};

std::vector<attachment_info> index_attachments(const parsed_message& msg);

} // namespace mailguard

#endif // MAILGUARD_ATTACHMENT_INDEX_H