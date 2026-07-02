#include "mailguard/message_parser.h"
#include "mailguard/diagnostic_report.h"
#include "mailguard/byte_view.h"
#include <cstdint>

extern "C" int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size) {
    mailguard::byte_view input(data, size);
    auto msg = mailguard::parse_message(input);
    mailguard::create_diagnostic_report(msg);
    return 0;
}