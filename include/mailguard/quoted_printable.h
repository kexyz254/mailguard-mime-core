// quoted_printable.h - MailGuard MIME Core
// Decodes quoted-printable transfer encoding (RFC 2045).

#ifndef MAILGUARD_QUOTED_PRINTABLE_H
#define MAILGUARD_QUOTED_PRINTABLE_H

#include <cstddef>
#include <cstdint>
#include <vector>

namespace mailguard {

std::vector<uint8_t> decode_quoted_printable(const uint8_t* data, size_t size);

} // namespace mailguard

#endif // MAILGUARD_QUOTED_PRINTABLE_H