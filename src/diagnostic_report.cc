// diagnostic_report.cc - Detailed diagnostic report generator.

#include "mailguard/diagnostic_report.h"
#include "mailguard/attachment_index.h"
#include "mailguard/url_extractor.h"
#include "mailguard/mime_type_utils.h"
#include <string>
#include <vector>

namespace mailguard {

diagnostic_report create_diagnostic_report(const parsed_message& msg) {
    diagnostic_report report;
    report.header_count = msg.headers.size();
    report.has_multipart = msg.root_part.is_multipart;

    auto attachments = index_attachments(msg);
    report.attachment_count = attachments.size();

    // Extract URLs from text body parts
    std::string body_text;
    if (!msg.root_part.body.empty()) {
        body_text.assign(reinterpret_cast<const char*>(msg.root_part.body.data()), msg.root_part.body.size());
    }
    // Also extract from sub-parts if multipart
    if (msg.root_part.is_multipart) {
        for (auto& sub : msg.root_part.sub_parts) {
            if (!sub->body.empty()) {
                std::string part_text(reinterpret_cast<const char*>(sub->body.data()), sub->body.size());
                body_text += part_text;
            }
        }
    }
    report.urls = extract_urls(body_text);

    // Add attachment details
    for (auto& att : attachments) {
        report.attachment_details.push_back(att.filename + " (" + std::to_string(att.size) + " bytes)");
    }

    return report;
}

} // namespace mailguard