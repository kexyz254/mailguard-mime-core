// dmarc_record_parser.h – Parses DMARC records (RFC 7489)
#ifndef MAILGUARD_DMARC_RECORD_PARSER_H
#define MAILGUARD_DMARC_RECORD_PARSER_H

#include <string>
#include <vector>
#include <utility>

namespace mailguard {

struct dmarc_record {
    std::string version;          // "DMARC1"
    std::string policy;           // "none", "quarantine", "reject"
    std::string subdomain_policy; // "sp="
    int percentage;               // "pct="
    std::string rua;              // aggregate report URI
    std::string ruf;              // forensic report URI
    std::string alignment_dkim;   // "adkim="
    std::string alignment_spf;    // "aspf="
    std::string failure_options;  // "fo="
    std::string report_format;    // "rf="
    int reporting_interval;       // "ri="
};

dmarc_record parse_dmarc_record(const std::string& record);
bool is_dmarc_valid(const dmarc_record& rec);

} // namespace mailguard

#endif