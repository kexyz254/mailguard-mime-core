#include "mailguard/auth_verdict.h"
#include <algorithm>
namespace mailguard {
auth_result evaluate_auth(const std::string& spf_record,
                          const std::vector<dkim_signature>& dkim_sigs,
                          const std::string& dmarc_record_str,
                          const std::string& header_from_domain) {
    auth_result res;
    // SPF
    auto spf_terms = parse_spf_record(spf_record);
    res.spf_pass = !spf_terms.empty() && validate_spf_syntax(spf_record);
    // DKIM
    res.dkim_pass = false;
    for (const auto& sig : dkim_sigs) {
        if (!sig.domain.empty() && sig.domain == header_from_domain) {
            res.dkim_pass = true;
            break;
        }
    }
    // DMARC
    dmarc_record dmarc = parse_dmarc_record(dmarc_record_str);
    res.dmarc_pass = is_dmarc_valid(dmarc) && (dmarc.policy != "reject" || res.spf_pass || res.dkim_pass);
    res.dmarc_policy = dmarc.policy;
    // Disposition
    if (dmarc.policy == "reject") res.disposition = "reject";
    else if (dmarc.policy == "quarantine") res.disposition = "quarantine";
    else res.disposition = "none";
    // Override with subdomain policy if needed (simplified)
    return res;
}
}
