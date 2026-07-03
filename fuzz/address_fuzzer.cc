#include "mailguard/address_parser.h"
#include <cstdint>
#include <string>
extern "C" int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size) {
    std::string input(reinterpret_cast<const char*>(data), size);
    mailguard::parse_address_list(input);
    return 0;
}
