// mime_walker.h – Recursive MIME tree traversal with visitor pattern
#ifndef MAILGUARD_MIME_WALKER_H
#define MAILGUARD_MIME_WALKER_H

#include "mailguard/message_parser.h"
#include <functional>
#include <string>
#include <vector>

namespace mailguard {

using part_visitor = std::function<void(const mime_part& part, int depth, bool is_last)>;
using header_visitor = std::function<void(const rfc822_header& header, const mime_part& part)>;

// Walk the MIME tree depth‑first, calling visitor for each part.
void walk_mime_tree(const mime_part& root, part_visitor visitor, int depth = 0);

// Walk all headers in all parts of the message (includes root headers).
void walk_all_headers(const parsed_message& msg, header_visitor visitor);

// Extract all leaf parts (non‑multipart) in order.
std::vector<const mime_part*> collect_leaf_parts(const mime_part& root);

// Extract all parts with a given Content‑Type.
std::vector<const mime_part*> find_parts_by_type(const mime_part& root,
                                                 const std::string& mime_type);

// Extract all attachments (as defined by Content‑Disposition: attachment).
std::vector<const mime_part*> collect_attachments(const mime_part& root);

// Count total number of parts (including nested).
size_t count_parts(const mime_part& root);

// Compute total size of all leaf bodies.
size_t total_body_size(const mime_part& root);

} // namespace mailguard

#endif // MAILGUARD_MIME_WALKER_H