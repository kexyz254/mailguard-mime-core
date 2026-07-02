// mailguard_encoding_tests.cc - Tests for base64, quoted-printable, transfer encoding

#include "mailguard/base64_decoder.h"
#include "mailguard/quoted_printable.h"
#include "mailguard/transfer_encoding.h"
#include <cassert>
#include <cstring>
#include <iostream>
#include <string>
#include <vector>

using namespace mailguard;

void test_base64_decode_basic() {
    const uint8_t data[] = "YWJj";
    auto res = decode_base64(data, 4);
    std::string s(res.begin(), res.end());
    assert(s == "abc");
}

void test_base64_with_padding() {
    const uint8_t data[] = "YQ==";
    auto res = decode_base64(data, 4);
    std::string s(res.begin(), res.end());
    assert(s == "a");
}

void test_base64_whitespace() {
    const uint8_t data[] = "YW\r\nJj";
    auto res = decode_base64(data, 6);
    std::string s(res.begin(), res.end());
    assert(s == "abc");
}

void test_qp_decode_basic() {
    const uint8_t data[] = "Hello=20World";
    auto res = decode_quoted_printable(data, 13);
    std::string s(res.begin(), res.end());
    assert(s == "Hello World");
}

void test_qp_soft_break() {
    const uint8_t data[] = "a=\r\nb";
    auto res = decode_quoted_printable(data, 5);
    std::string s(res.begin(), res.end());
    assert(s == "ab");
}

void test_parse_encoding_header() {
    assert(parse_encoding_header("base64") == transfer_encoding_type::BASE64);
    assert(parse_encoding_header("quoted-printable") == transfer_encoding_type::QUOTED_PRINTABLE);
    assert(parse_encoding_header("7bit") == transfer_encoding_type::SEVEN_BIT);
}

void test_decode_transfer_base64() {
    const uint8_t data[] = "YQ==";
    auto res = decode_transfer_encoding(transfer_encoding_type::BASE64, data, 4);
    std::string s(res.begin(), res.end());
    assert(s == "a");
}

int main() {
    test_base64_decode_basic();
    test_base64_with_padding();
    test_base64_whitespace();
    test_qp_decode_basic();
    test_qp_soft_break();
    test_parse_encoding_header();
    test_decode_transfer_base64();
    std::cout << "All encoding tests passed.\n";
    return 0;
}