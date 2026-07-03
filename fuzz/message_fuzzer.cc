#include "mailguard/message_parser.h"
#include "mailguard/byte_view.h"
#include <cstdint>
extern "C" int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size) {
    mailguard::byte_view input(data, size);
    mailguard::parse_message(input);
    return 0;
}
