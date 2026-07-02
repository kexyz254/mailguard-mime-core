// diagnostic_report.h - MailGuard MIME Core
// Detailed security-focused diagnostic report.

#ifndef MAILGUARD_DIAGNOSTIC_REPORT_H
#define MAILGUARD_DIAGNOSTIC_REPORT_H

#include "mailguard/message_parser.h"
#include <string>
#include <vector>

namespace mailguard {

struct diagnostic_report {
    bool has_multipart;
    size_t header_count;
    size_t attachment_count;
    std::vector<std::string> urls;
    std::vector<std::string> attachment_details;
};

diagnostic_report create_diagnostic_report(const parsed_message& msg);

} // namespace mailguard

#endif // MAILGUARD_DIAGNOSTIC_REPORT_H