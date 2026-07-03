// email_threat_analyzer.h – Comprehensive email security threat assessment
#ifndef MAILGUARD_EMAIL_THREAT_ANALYZER_H
#define MAILGUARD_EMAIL_THREAT_ANALYZER_H
#include "mailguard/message_parser.h"
#include "mailguard/auth_verdict.h"
#include "mailguard/received_chain_analyzer.h"
#include <string>
#include <vector>
namespace mailguard {
struct threat_score {
    int score; // 0-100
    std::vector<std::string> findings;
    bool is_malicious;
    std::string recommendation;
};
threat_score analyze_email_threat(const parsed_message& msg,
                                  const std::string& spf_record,
                                  const std::vector<dkim_signature>& dkim_sigs,
                                  const std::string& dmarc_record_str,
                                  const std::vector<std::string>& received_headers);
}
#endif
