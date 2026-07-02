
// transfer_encoding.cc - MailGuard MIME Core implementation

#include "mailguard/transfer_encoding.h"
#include "mailguard/base64_decoder.h"
#include "mailguard/quoted_printable.h"
#include <algorithm>
#include <cctype>
#include <string>
#include <vector>

namespace mailguard {

transfer_encoding_type parse_encoding_header(const std::string& value) {
    std::string lower;
    lower.reserve(value.size());
    for (char c : value) {
        if (c == ' ' || c == '\t') continue; // ignore whitespace
        lower.push_back(static_cast<char>(std::tolower(c)));
    }
    if (lower == "base64") return transfer_encoding_type::BASE64;
    if (lower == "quoted-printable") return transfer_encoding_type::QUOTED_PRINTABLE;
    if (lower == "7bit") return transfer_encoding_type::SEVEN_BIT;
    if (lower == "8bit") return transfer_encoding_type::EIGHT_BIT;
    if (lower == "binary") return transfer_encoding_type::BINARY;
    return transfer_encoding_type::UNKNOWN;
}

std::vector<uint8_t> decode_transfer_encoding(transfer_encoding_type enc,
                                              const uint8_t* data,
                                              size_t size) {
    switch (enc) {
        case transfer_encoding_type::BASE64:
            return decode_base64(data, size);
        case transfer_encoding_type::QUOTED_PRINTABLE:
            return decode_quoted_printable(data, size);
        case transfer_encoding_type::SEVEN_BIT:
        case transfer_encoding_type::EIGHT_BIT:
        case transfer_encoding_type::BINARY:
        case transfer_encoding_type::UNKNOWN:
        default:
            // For unencoded types, treat as literal bytes
            return std::vector<uint8_t>(data, data + size);
    }
}

} // namespace mailguard