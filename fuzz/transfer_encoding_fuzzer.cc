#include "mailguard/transfer_encoding.h"
#include "mailguard/base64_decoder.h"
#include "mailguard/quoted_printable.h"
#include <cstdint>
#include <vector>

extern "C" int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size) {
    if (size == 0) return 0;
    // First byte selects encoding: 0 = base64, 1 = quoted-printable, 2+ = raw
    uint8_t selector = data[0];
    const uint8_t* payload = data + 1;
    size_t payload_size = size - 1;

    if (selector == 0) {
        mailguard::decode_base64(payload, payload_size);
    } else if (selector == 1) {
        mailguard::decode_quoted_printable(payload, payload_size);
    } else {
        // Just try to parse encoding header value from a string
        std::string enc(reinterpret_cast<const char*>(payload), payload_size);
        mailguard::parse_encoding_header(enc);
    }
    return 0;
}