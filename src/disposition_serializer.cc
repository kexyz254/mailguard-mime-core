// disposition_serializer.cc – Canonical Content-Disposition string builder
#include "mailguard/disposition_serializer.h"
#include <sstream>

namespace mailguard {

std::string serialize_content_disposition(
    const std::string& disposition_type,
    const std::vector<std::pair<std::string, std::string>>& params) {

    std::ostringstream out;
    out << disposition_type;

    for (const auto& param : params) {
        out << "; ";
        out << param.first << "=";

        bool needs_quote = false;
        for (char c : param.second) {
            if (c == ' ' || c == '\t' || c == '"' || c == '\\' ||
                c == ';' || c == ',' || c == '\r' || c == '\n' ||
                static_cast<unsigned char>(c) > 127) {
                needs_quote = true;
                break;
            }
        }

        if (needs_quote) {
            out << '"';
            for (char c : param.second) {
                if (c == '"' || c == '\\') out << '\\';
                out << c;
            }
            out << '"';
        } else {
            out << param.second;
        }
    }

    return out.str();
}

} // namespace mailguard