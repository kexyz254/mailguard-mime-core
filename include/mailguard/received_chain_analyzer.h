// received_chain_analyzer.h – Parses a chain of Received headers for spoof detection
#ifndef MAILGUARD_RECEIVED_CHAIN_ANALYZER_H
#define MAILGUARD_RECEIVED_CHAIN_ANALYZER_H
#include "mailguard/received_header_parser.h"
#include <string>
#include <vector>
namespace mailguard {
struct hop_analysis {
    std::string from; std::string by;
    bool is_suspicious; std::string reason;
};
std::vector<hop_analysis> analyze_received_chain(const std::vector<std::string>& received_headers);
}
#endif
