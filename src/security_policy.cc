// security_policy.cc - Enhanced security policy evaluator.

#include "mailguard/security_policy.h"
#include "mailguard/attachment_index.h"
#include "mailguard/url_extractor.h"
#include "mailguard/mime_type_utils.h"
#include <algorithm>
#include <string>
#include <vector>

namespace mailguard {

policy_result evaluate_security_policy(const parsed_message& msg,
                                       const std::vector<std::string>& blocked_extensions,
                                       size_t max_attachment_size) {
    // Check attachments
    auto attachments = index_attachments(msg);
    for (auto& att : attachments) {
        if (att.size > max_attachment_size) {
            return {true, "Attachment '" + att.filename + "' exceeds maximum size"};
        }
        std::string ext;
        size_t dot = att.filename.find_last_of('.');
        if (dot != std::string::npos) {
            ext = att.filename.substr(dot + 1);
            std::transform(ext.begin(), ext.end(), ext.begin(), ::tolower);
            if (std::find(blocked_extensions.begin(), blocked_extensions.end(), ext) != blocked_extensions.end()) {
                return {true, "Blocked attachment extension: " + ext};
            }
        }
        // Block known dangerous MIME types
        if (att.mime_type == "application/x-msdownload" || att.mime_type == "application/x-msdos-program") {
            return {true, "Blocked executable MIME type: " + att.mime_type};
        }
    }

    // Check URLs for suspicious schemes
    std::string body_text(reinterpret_cast<const char*>(msg.root_part.body.data()), msg.root_part.body.size());
    auto urls = extract_urls(body_text);
    for (auto& url : urls) {
        if (url.find("javascript:") == 0 || url.find("data:") == 0) {
            return {true, "Blocked dangerous URL scheme"};
        }
    }

    return {false, ""};
}

} // namespace mailguard