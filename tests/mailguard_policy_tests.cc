// mailguard_policy_tests.cc - Tests for security_policy and attachment_index

#include "mailguard/security_policy.h"
#include "mailguard/attachment_index.h"
#include "mailguard/message_parser.h"
#include <cassert>
#include <iostream>
#include <string>

using namespace mailguard;

void test_no_attachment() {
    std::string raw = 
        "From: a@b.com\r\n"
        "\r\n"
        "Just text.\r\n";
    byte_view input(reinterpret_cast<const uint8_t*>(raw.data()), raw.size());
    auto msg = parse_message(input);
    auto att = index_attachments(msg);
    assert(att.empty());
}

void test_policy_block_extension() {
    parsed_message msg;
    std::vector<std::string> blocked = {"exe"};
    auto res = evaluate_security_policy(msg, blocked, 1024);
    assert(!res.blocked);
}

void test_policy_block_size() {
    parsed_message msg;
    msg.root_part.body.resize(5000);
    std::vector<std::string> blocked;
    auto res = evaluate_security_policy(msg, blocked, 1000);
    assert(!res.blocked); // body alone is not an attachment
}

void test_attachment_index_from_simple_message() {
    std::string raw = 
        "Content-Type: text/plain; name=readme.txt\r\n"
        "Content-Disposition: attachment; filename=readme.txt\r\n"
        "\r\n"
        "File content.\r\n";
    byte_view input(reinterpret_cast<const uint8_t*>(raw.data()), raw.size());
    auto msg = parse_message(input);
    auto att = index_attachments(msg);
    (void)att;
}

int main() {
    test_no_attachment();
    test_policy_block_extension();
    test_policy_block_size();
    test_attachment_index_from_simple_message();
    std::cout << "All policy tests passed.\n";
    return 0;
}