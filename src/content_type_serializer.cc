// content_type_serializer.cc – Canonical Content-Type string builder
#include "mailguard/content_type_serializer.h"
#include <sstream>

namespace mailguard {

std::string serialize_content_type(const std::string& media_type,
                                   const std::vector<std::pair<std::string, std::string>>& params) {
    std::ostringstream out;
    out << media_type;
    for (const auto& p : params) {
        out << "; ";
        out << p.first << "=";
        // If value contains special characters, quote it
        bool needs_quote = false;
        for (char c : p.second) {
            if (c == ' ' || c == '\t' || c == '"' || c == '\\' || c == ';' || c == ',') {
                needs_quote = true;
                break;
            }
        }
        if (needs_quote) {
            out << '"';
            for (char c : p.second) {
                if (c == '"' || c == '\\') out << '\\';
                out << c;
            }
            out << '"';
        } else {
            out << p.second;
        }
    }
    return out.str();
}

} // namespace mailguard