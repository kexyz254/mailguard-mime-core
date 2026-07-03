// mime_walker.cc – Recursive MIME tree traversal
#include "mailguard/mime_walker.h"
#include "mailguard/mime_type_utils.h"
#include <algorithm>

namespace mailguard {

void walk_mime_tree(const mime_part& root, part_visitor visitor, int depth) {
    // Visit current part
    visitor(root, depth, root.sub_parts.empty());

    // Recurse into children
    for (size_t i = 0; i < root.sub_parts.size(); ++i) {
        walk_mime_tree(*root.sub_parts[i], visitor, depth + 1);
    }
}

void walk_all_headers(const parsed_message& msg, header_visitor visitor) {
    // Root message headers belong to the message itself, not a part.
    // We create a temporary empty part to pass to the visitor.
    mime_part dummy;
    for (const auto& h : msg.headers) {
        visitor(h, dummy);
    }

    // Walk all parts and emit their headers
    walk_mime_tree(msg.root_part, [&visitor](const mime_part& part, int depth, bool) {
        for (const auto& h : part.headers) {
            visitor(h, part);
        }
    });
}

std::vector<const mime_part*> collect_leaf_parts(const mime_part& root) {
    std::vector<const mime_part*> leaves;
    walk_mime_tree(root, [&leaves](const mime_part& part, int, bool is_leaf) {
        if (is_leaf && !part.sub_parts.empty() == false) { // leaf has no children
            leaves.push_back(&part);
        }
    });
    return leaves;
}

std::vector<const mime_part*> find_parts_by_type(const mime_part& root,
                                                 const std::string& mime_type) {
    std::vector<const mime_part*> result;
    std::string target = normalise_mime_type(mime_type);
    walk_mime_tree(root, [&](const mime_part& part, int, bool) {
        for (const auto& h : part.headers) {
            if (h.name == "content-type") {
                if (normalise_mime_type(h.body) == target) {
                    result.push_back(&part);
                }
                break;
            }
        }
    });
    return result;
}

std::vector<const mime_part*> collect_attachments(const mime_part& root) {
    std::vector<const mime_part*> attachments;
    walk_mime_tree(root, [&attachments](const mime_part& part, int, bool) {
        for (const auto& h : part.headers) {
            if (h.name == "content-disposition" && h.body.find("attachment") != std::string::npos) {
                attachments.push_back(&part);
                break;
            }
        }
    });
    return attachments;
}

size_t count_parts(const mime_part& root) {
    size_t count = 0;
    walk_mime_tree(root, [&count](const mime_part&, int, bool) { ++count; });
    return count;
}

size_t total_body_size(const mime_part& root) {
    size_t total = 0;
    walk_mime_tree(root, [&total](const mime_part& part, int, bool is_leaf) {
        total += part.body.size();
        // For multipart parts, the body is typically empty; we sum leaf bodies.
    });
    return total;
}

} // namespace mailguard