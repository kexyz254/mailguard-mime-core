// rfc2231_parameter_parser.cc - Full RFC 2231 parameter continuation combiner.

#include "mailguard/rfc2231_parameter_parser.h"
#include <algorithm>
#include <cctype>
#include <map>
#include <string>
#include <utility>
#include <vector>

namespace mailguard {

namespace {

bool is_extended_key(const std::string& key, std::string& base, int& section, bool& has_charset) {
    size_t star = key.find('*');
    if (star == std::string::npos) return false;
    base = key.substr(0, star);
    std::string rest = key.substr(star + 1);
    if (rest.empty()) return false;
    size_t pos = 0;
    section = 0;
    while (pos < rest.size() && std::isdigit(rest[pos])) {
        section = section * 10 + (rest[pos] - '0');
        ++pos;
    }
    if (pos == 0) return false;
    has_charset = (pos < rest.size() && rest[pos] == '*');
    return true;
}

std::string percent_decode(const std::string& s) {
    std::string out;
    for (size_t i = 0; i < s.size(); ++i) {
        if (s[i] == '%' && i + 2 < s.size() &&
            std::isxdigit(static_cast<unsigned char>(s[i+1])) &&
            std::isxdigit(static_cast<unsigned char>(s[i+2]))) {
            int hi = s[i+1] <= '9' ? s[i+1]-'0' : std::tolower(s[i+1])-'a'+10;
            int lo = s[i+2] <= '9' ? s[i+2]-'0' : std::tolower(s[i+2])-'a'+10;
            out.push_back(static_cast<char>((hi << 4) | lo));
            i += 2;
        } else {
            out.push_back(s[i]);
        }
    }
    return out;
}

} // anonymous namespace

std::vector<std::pair<std::string, std::string>> combine_rfc2231_params(
    const std::vector<std::pair<std::string, std::string>>& raw_params) {

    std::map<std::string, std::map<int, std::pair<bool, std::string>>> continuations; // base -> section -> (has_charset, value)
    std::vector<std::pair<std::string, std::string>> result;
    std::map<std::string, std::string> plain_params;

    for (auto& p : raw_params) {
        std::string base;
        int section = 0;
        bool has_charset = false;
        if (is_extended_key(p.first, base, section, has_charset)) {
            continuations[base][section] = {has_charset, p.second};
        } else {
            plain_params[p.first] = p.second;
        }
    }

    for (auto& kv : continuations) {
        std::string combined;
        // Determine if section 0 has charset info
        if (kv.second.count(0) && kv.second[0].first) {
            // section 0 contains charset'language'encoded_value
            std::string sec0 = kv.second[0].second;
            size_t first_quote = sec0.find('\'');
            if (first_quote != std::string::npos) {
                size_t second_quote = sec0.find('\'', first_quote + 1);
                if (second_quote != std::string::npos) {
                    std::string charset = sec0.substr(0, first_quote);
                    std::string lang = sec0.substr(first_quote + 1, second_quote - first_quote - 1);
                    std::string encoded = sec0.substr(second_quote + 1);
                    combined = percent_decode(encoded);
                } else {
                    combined = sec0; // malformed, take as-is
                }
            } else {
                combined = sec0;
            }
        } else if (kv.second.count(0)) {
            combined = kv.second[0].second;
        }
        // Append subsequent sections
        for (int i = 1; kv.second.count(i); ++i) {
            combined += kv.second[i].second;
        }
        plain_params[kv.first] = combined;
    }

    for (auto& p : plain_params) {
        result.push_back(p);
    }
    return result;
}

} // namespace mailguard