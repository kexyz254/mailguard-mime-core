// rfc2231_parameter_parser.cc - MailGuard MIME Core implementation
// RFC 2231 parameter continuation combiner.

#include "mailguard/rfc2231_parameter_parser.h"
#include <algorithm>
#include <cctype>
#include <map>
#include <string>
#include <utility>
#include <vector>

namespace mailguard {

namespace {

bool is_extended_key(const std::string& key, std::string& base, int& section) {
    // Matches key*section or key*section* (extended initial or continuation)
    size_t star = key.find('*');
    if (star == std::string::npos) return false;
    base = key.substr(0, star);
    std::string rest = key.substr(star + 1);
    if (rest.empty()) return false; // just key* (no section)
    // Check if rest is a number, possibly followed by another '*'
    size_t pos = 0;
    section = 0;
    while (pos < rest.size() && rest[pos] >= '0' && rest[pos] <= '9') {
        section = section * 10 + (rest[pos] - '0');
        ++pos;
    }
    if (pos == 0) return false; // not a number
    // If there is a trailing '*', it's extended value (charset'lang'value)
    // We'll ignore charset/lang here, just combine value later.
    return true;
}

std::string decode_rfc2231_value(const std::string& value) {
    std::string out;
    for (size_t i = 0; i < value.size(); ++i) {
        if (value[i] == '%' && i + 2 < value.size()) {
            int high = std::isxdigit(value[i+1]) ? (std::tolower(value[i+1]) <= '9' ? value[i+1]-'0' : std::tolower(value[i+1])-'a'+10) : -1;
            int low = std::isxdigit(value[i+2]) ? (std::tolower(value[i+2]) <= '9' ? value[i+2]-'0' : std::tolower(value[i+2])-'a'+10) : -1;
            if (high >= 0 && low >= 0) {
                out.push_back(static_cast<char>((high << 4) | low));
                i += 2;
                continue;
            }
        }
        out.push_back(value[i]);
    }
    return out;
}

} // anonymous namespace

std::vector<std::pair<std::string, std::string>> combine_rfc2231_params(
    const std::vector<std::pair<std::string, std::string>>& raw_params) {
    
    std::map<std::string, std::map<int, std::string>> continuations;
    std::vector<std::pair<std::string, std::string>> result;
    std::map<std::string, std::string> plain_params;

    for (auto& p : raw_params) {
        std::string base;
        int section = 0;
        if (is_extended_key(p.first, base, section)) {
            // This is a continued parameter
            // Decode the value (ignore charset/language for now)
            continuations[base][section] = decode_rfc2231_value(p.second);
        } else {
            plain_params[p.first] = p.second;
        }
    }

    // Combine continuations for each base
    for (auto& kv : continuations) {
        std::string combined;
        // For sections starting at 0, check if section 0 has charset'lang'value
        // Our simple combiner just concatenates all section values in order.
        for (auto& sec : kv.second) {
            combined += sec.second;
        }
        // Prefer the extended combined value over any plain value with the same base name
        plain_params[kv.first] = combined;
    }

    // Build final list
    for (auto& p : plain_params) {
        result.push_back(p);
    }

    return result;
}

} // namespace mailguard