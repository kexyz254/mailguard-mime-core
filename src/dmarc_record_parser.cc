// dmarc_record_parser.cc – RFC 7489 DMARC record parser
#include "mailguard/dmarc_record_parser.h"
#include <algorithm>
#include <cctype>
#include <cstdlib>
#include <sstream>
#include <string>
#include <vector>

namespace mailguard {

namespace {

std::string lower(const std::string& s) {
    std::string r = s;
    std::transform(r.begin(), r.end(), r.begin(), ::tolower);
    return r;
}

void skip_ws(const std::string& s, size_t& pos) {
    while (pos < s.size() && (s[pos] == ' ' || s[pos] == '\t')) ++pos;
}

std::pair<std::string, std::string> parse_tag(const std::string& s, size_t& pos) {
    skip_ws(s, pos);
    std::string key;
    while (pos < s.size() && s[pos] != '=' && s[pos] != ';') {
        key.push_back(s[pos++]);
    }
    if (pos < s.size() && s[pos] == '=') ++pos;
    std::string value;
    while (pos < s.size() && s[pos] != ';') {
        value.push_back(s[pos++]);
    }
    if (pos < s.size()) ++pos; // skip ';'
    return {lower(key), value};
}

} // anonymous namespace

dmarc_record parse_dmarc_record(const std::string& record) {
    dmarc_record rec;
    rec.version = "DMARC1";
    rec.policy = "none";
    rec.subdomain_policy = "";
    rec.percentage = 100;
    rec.alignment_dkim = "r";
    rec.alignment_spf = "r";
    rec.reporting_interval = 86400;

    size_t pos = 0;
    // First token must be "v=DMARC1"
    skip_ws(record, pos);
    if (record.compare(pos, 8, "v=DMARC1") != 0) return rec;
    pos += 8;
    while (pos < record.size()) {
        auto [key, value] = parse_tag(record, pos);
        if (key.empty()) continue;
        if (key == "p") rec.policy = lower(value);
        else if (key == "sp") rec.subdomain_policy = lower(value);
        else if (key == "pct") rec.percentage = std::atoi(value.c_str());
        else if (key == "rua") rec.rua = value;
        else if (key == "ruf") rec.ruf = value;
        else if (key == "adkim") rec.alignment_dkim = lower(value);
        else if (key == "aspf") rec.alignment_spf = lower(value);
        else if (key == "fo") rec.failure_options = value;
        else if (key == "rf") rec.report_format = value;
        else if (key == "ri") rec.reporting_interval = std::atoi(value.c_str());
    }
    return rec;
}

bool is_dmarc_valid(const dmarc_record& rec) {
    if (rec.version != "DMARC1") return false;
    if (rec.policy != "none" && rec.policy != "quarantine" && rec.policy != "reject") return false;
    if (!rec.subdomain_policy.empty() && rec.subdomain_policy != "none" &&
        rec.subdomain_policy != "quarantine" && rec.subdomain_policy != "reject") return false;
    if (rec.percentage < 0 || rec.percentage > 100) return false;
    if (rec.alignment_dkim != "r" && rec.alignment_dkim != "s") return false;
    if (rec.alignment_spf != "r" && rec.alignment_spf != "s") return false;
    return true;
}

} // namespace mailguard