// security_policy.h - MailGuard MIME Core
// Security policy evaluation for mail messages.

#ifndef MAILGUARD_SECURITY_POLICY_H
#define MAILGUARD_SECURITY_POLICY_H

#include "mailguard/message_parser.h"
#include <string>
#include <vector>

namespace mailguard {

struct policy_result {
    bool blocked;
    std::string reason;
};

policy_result evaluate_security_policy(const parsed_message& msg,
                                       const std::vector<std::string>& blocked_extensions,
                                       size_t max_attachment_size);

} // namespace mailguard

#endif // MAILGUARD_SECURITY_POLICY_H