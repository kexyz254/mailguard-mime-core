// spf_record_parser.cc – RFC 7208 SPF record parser
#include "mailguard/spf_record_parser.h"
#include <cctype>
#include <sstream>
#include <string>
#include <vector>

namespace mailguard {

namespace {

spf_qualifier qualifier_from_char(char c) {
    switch (c) {
        case '+': return spf_qualifier::PASS;
        case '-': return spf_qualifier::FAIL;
        case '~': return spf_qualifier::SOFTFAIL;
        case '?': return spf_qualifier::NEUTRAL;
        default:  return spf_qualifier::UNKNOWN;
    }
}

spf_mechanism mechanism_from_name(const std::string& name) {
    if (name == "all") return spf_mechanism::ALL;
    if (name == "include") return spf_mechanism::INCLUDE;
    if (name == "a") return spf_mechanism::A;
    if (name == "mx") return spf_mechanism::MX;
    if (name == "ptr") return spf_mechanism::PTR;
    if (name == "ip4") return spf_mechanism::IP4;
    if (name == "ip6") return spf_mechanism::IP6;
    if (name == "exists") return spf_mechanism::EXISTS;
    if (name == "redirect") return spf_mechanism::REDIRECT;
    return spf_mechanism::UNKNOWN;
}

} // anonymous namespace

std::vector<spf_term> parse_spf_record(const std::string& record) {
    std::vector<spf_term> terms;
    // First token must be "v=spf1"
    size_t pos = 0;
    while (pos < record.size() && (record[pos] == ' ' || record[pos] == '\t')) ++pos;
    if (record.compare(pos, 6, "v=spf1") != 0) return terms;
    pos += 6;
    while (pos < record.size()) {
        while (pos < record.size() && (record[pos] == ' ' || record[pos] == '\t')) ++pos;
        if (pos >= record.size()) break;
        spf_term term;
        term.qualifier = spf_qualifier::PASS; // default
        // Check for qualifier
        if (record[pos] == '+' || record[pos] == '-' || record[pos] == '~' || record[pos] == '?') {
            term.qualifier = qualifier_from_char(record[pos]);
            ++pos;
        }
        // Read mechanism name
        size_t start = pos;
        while (pos < record.size() && record[pos] != ':' && record[pos] != ' ' && record[pos] != '\t') ++pos;
        std::string mech_name = record.substr(start, pos - start);
        for (char& c : mech_name) c = static_cast<char>(std::tolower(c));
        term.mechanism = mechanism_from_name(mech_name);
        // Read value after colon
        if (pos < record.size() && record[pos] == ':') {
            ++pos;
            size_t val_start = pos;
            while (pos < record.size() && record[pos] != ' ' && record[pos] != '\t') ++pos;
            term.value = record.substr(val_start, pos - val_start);
        }
        term.raw = record.substr(start, pos - start);
        terms.push_back(term);
    }
    return terms;
}

bool validate_spf_syntax(const std::string& record) {
    if (record.empty()) return false;
    size_t pos = 0;
    while (pos < record.size() && (record[pos] == ' ' || record[pos] == '\t')) ++pos;
    if (record.compare(pos, 6, "v=spf1") != 0) return false;
    pos += 6;
    if (pos >= record.size()) return false; // at least one mechanism required
    bool has_all = false;
    while (pos < record.size()) {
        while (pos < record.size() && (record[pos] == ' ' || record[pos] == '\t')) ++pos;
        if (pos >= record.size()) break;
        if (record[pos] == '+' || record[pos] == '-' || record[pos] == '~' || record[pos] == '?') ++pos;
        size_t mech_start = pos;
        while (pos < record.size() && record[pos] != ':' && record[pos] != ' ' && record[pos] != '\t') ++pos;
        std::string mech = record.substr(mech_start, pos - mech_start);
        for (char& c : mech) c = static_cast<char>(std::tolower(c));
        if (mech == "all") has_all = true;
        if (pos < record.size() && record[pos] == ':') {
            ++pos;
            while (pos < record.size() && record[pos] != ' ' && record[pos] != '\t') ++pos;
        }
        if (mech.empty()) return false;
    }
    return has_all; // RFC 7208: must end with "all"
}

} // namespace mailguard