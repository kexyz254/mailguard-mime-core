#include "mailguard/rfc822_header.h"
#include "mailguard/byte_view.h"
#include <cstdint>
extern "C" int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size) {
    mailguard::byte_view input(data, size);
    mailguard::rfc822_header::parse_one(input);
    return 0;
}
