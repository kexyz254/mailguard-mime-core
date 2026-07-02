// mailguard_message_tests.cc - Tests for message_parser

#include "mailguard/message_parser.h"
#include <cassert>
#include <cstring>
#include <iostream>
#include <string>

using namespace mailguard;

void test_simple_message() {
    std::string raw = 
        "From: sender@example.com\r\n"
        "To: recipient@example.com\r\n"
        "Subject: Test\r\n"
        "\r\n"
        "Body text here.\r\n";

    byte_view input(reinterpret_cast<const uint8_t*>(raw.data()), raw.size());
    parsed_message msg = parse_message(input);
    assert(msg.headers.size() >= 3);
    // Check that root_part is not multipart
    assert(!msg.root_part.is_multipart);
    assert(msg.root_part.body.size() > 0);
}

void test_multipart_message() {
    std::string raw = 
        "From: someone@example.com\r\n"
        "Content-Type: multipart/alternative; boundary=--abc\r\n"
        "\r\n"
        "----abc\r\n"
        "Content-Type: text/plain\r\n"
        "\r\n"
        "Hello\r\n"
        "----abc--\r\n";

    byte_view input(reinterpret_cast<const uint8_t*>(raw.data()), raw.size());
    parsed_message msg = parse_message(input);
    assert(msg.root_part.is_multipart);
    assert(msg.root_part.sub_parts.size() == 1);
}

int main() {
    test_simple_message();
    test_multipart_message();
    std::cout << "All message tests passed.\n";
    return 0;
}