// auth_verdict.h – Combines SPF, DKIM, DMARC into a single authentication verdict
#ifndef MAILGUARD_AUTH_VERDICT_H
#define MAILGUARD_AUTH_VERDICT_H
#include "mailguard/spf_record_parser.h"
#include "mailguard/dkim_signature_parser.h"
#include "mailguard/dmarc_record_parser.h"
#include <string>
#include <vector>
namespace mailguard {
struct auth_result {
    bool spf_pass;
    bool dkim_pass;
    bool dmarc_pass;
    std::string dmarc_policy; // "none","quarantine","reject"
    std::string disposition;  // "none","quarantine","reject"
};
auth_result evaluate_auth(const std::string& spf_record,
                          const std::vector<dkim_signature>& dkim_sigs,
                          const std::string& dmarc_record_str,
                          const std::string& header_from_domain);
}
#endif
