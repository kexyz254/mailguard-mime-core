// received_chain_analyzer.cc – Email forensics: Received chain analysis
#include "mailguard/received_chain_analyzer.h"
#include <algorithm>
#include <set>
#include <sstream>
namespace mailguard {
static bool is_private_ip(const std::string& host) {
    if (host.empty()) return false;
    if (host.find("10.") == 0 || host.find("192.168.") == 0) return true;
    if (host.find("172.") == 0) { int sec = atoi(host.c_str()+4); if (sec>=16&&sec<=31) return true; }
    if (host == "127.0.0.1" || host == "::1" || host == "localhost") return true;
    return false;
}
std::vector<hop_analysis> analyze_received_chain(const std::vector<std::string>& received_headers) {
    std::vector<hop_analysis> hops;
    std::set<std::string> seen_bys;
    for (const auto& hdr : received_headers) {
        auto parsed = parse_received_header(hdr);
        if (!parsed) continue;
        hop_analysis hop;
        hop.from = parsed->from;
        hop.by = parsed->by;
        hop.is_suspicious = false;
        if (hop.from.empty() || hop.by.empty()) { hop.is_suspicious = true; hop.reason = "Missing host"; }
        else if (is_private_ip(hop.from) && !is_private_ip(hop.by) && !seen_bys.empty()) {
            hop.is_suspicious = true; hop.reason = "Private IP in external chain";
        }
        else if (seen_bys.count(hop.by)) { hop.is_suspicious = true; hop.reason = "Duplicate receiving host"; }
        seen_bys.insert(hop.by);
        hops.push_back(hop);
    }
    return hops;
}
}
