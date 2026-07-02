#include "mailguard/security_policy.h"
#include "mailguard/message_parser.h"
#include "mailguard/byte_view.h"
#include <vector>
#include <string>
#include <cstdint>

extern "C" int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size) {
    mailguard::byte_view input(data, size);
    auto msg = mailguard::parse_message(input);
    std::vector<std::string> blocked = {"exe", "scr", "dll"};
    mailguard::evaluate_security_policy(msg, blocked, 1000000);
    return 0;
}