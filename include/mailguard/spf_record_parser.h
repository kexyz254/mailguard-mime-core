// spf_record_parser.h – Parses SPF TXT records (RFC 7208)
#ifndef MAILGUARD_SPF_RECORD_PARSER_H
#define MAILGUARD_SPF_RECORD_PARSER_H

#include <string>
#include <vector>

namespace mailguard {

enum class spf_mechanism { ALL, INCLUDE, A, MX, PTR, IP4, IP6, EXISTS, REDIRECT, UNKNOWN };
enum class spf_qualifier { PASS, FAIL, SOFTFAIL, NEUTRAL, UNKNOWN };

struct spf_term {
    spf_qualifier qualifier;
    spf_mechanism mechanism;
    std::string value;       // e.g., "192.168.0.0/24" or "_spf.example.com"
    std::string raw;
};

std::vector<spf_term> parse_spf_record(const std::string& record);
bool validate_spf_syntax(const std::string& record);

} // namespace mailguard

#endif