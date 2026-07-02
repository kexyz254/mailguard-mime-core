// transfer_encoding.h - MailGuard MIME Core
// Decodes Content-Transfer-Encoding: base64 or quoted-printable.

#ifndef MAILGUARD_TRANSFER_ENCODING_H
#define MAILGUARD_TRANSFER_ENCODING_H

#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

namespace mailguard {

enum class transfer_encoding_type {
    SEVEN_BIT,
    QUOTED_PRINTABLE,
    BASE64,
    EIGHT_BIT,
    BINARY,
    UNKNOWN
};

transfer_encoding_type parse_encoding_header(const std::string& value);
std::vector<uint8_t> decode_transfer_encoding(transfer_encoding_type enc,
                                              const uint8_t* data,
                                              size_t size);

} // namespace mailguard

#endif // MAILGUARD_TRANSFER_ENCODING_H