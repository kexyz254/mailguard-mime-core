// security_policy.cc - MailGuard MIME Core implementation

#include "mailguard/security_policy.h"
#include "mailguard/attachment_index.h"
#include <algorithm>
#include <string>
#include <vector>

namespace mailguard {

policy_result evaluate_security_policy(const parsed_message& msg,
                                       const std::vector<std::string>& blocked_extensions,
                                       size_t max_attachment_size) {
    auto attachments = index_attachments(msg);
    for (auto& att : attachments) {
        // Check size
        if (att.size > max_attachment_size) {
            return {true, "Attachment exceeds max size"};
        }
        // Check extension
        std::string ext;
        size_t dot = att.filename.find_last_of('.');
        if (dot != std::string::npos) {
            ext = att.filename.substr(dot + 1);
            std::transform(ext.begin(), ext.end(), ext.begin(), ::tolower);
            if (std::find(blocked_extensions.begin(), blocked_extensions.end(), ext) != blocked_extensions.end()) {
                return {true, "Blocked attachment extension: " + ext};
            }
        }
    }
    return {false, ""};
}

} // namespace mailguard