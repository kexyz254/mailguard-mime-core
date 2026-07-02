// diagnostic_report.cc - MailGuard MIME Core implementation

#include "mailguard/diagnostic_report.h"
#include "mailguard/attachment_index.h"
#include "mailguard/url_extractor.h"
#include <string>
#include <vector>

namespace mailguard {

diagnostic_report create_diagnostic_report(const parsed_message& msg) {
    diagnostic_report report;
    report.header_count = msg.headers.size();
    report.has_multipart = msg.root_part.is_multipart;

    auto attachments = index_attachments(msg);
    report.attachment_count = attachments.size();

    // Extract URLs from all text bodies (simplistic: just root part body)
    std::string body_text(reinterpret_cast<const char*>(msg.root_part.body.data()),
                          msg.root_part.body.size());
    report.urls = extract_urls(body_text);

    return report;
}

} // namespace mailguard