// base64_decoder.h - MailGuard MIME Core
// Decodes base64-encoded data as per RFC 4648.

#ifndef MAILGUARD_BASE64_DECODER_H
#define MAILGUARD_BASE64_DECODER_H

#include <cstddef>
#include <cstdint>
#include <vector>

namespace mailguard {

std::vector<uint8_t> decode_base64(const uint8_t* data, size_t size);

} // namespace mailguard

#endif // MAILGUARD_BASE64_DECODER_H