#include "mailguard/multipart_parser.h"
#include "mailguard/byte_view.h"
#include <string>
#include <cstdint>
extern "C" int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size) {
    if (size < 10) return 0;
    std::string boundary(reinterpret_cast<const char*>(data), 8);
    mailguard::byte_view body(data + 8, size - 8);
    mailguard::parse_multipart_body(boundary, body);
    return 0;
}
