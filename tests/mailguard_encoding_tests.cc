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

void test_base64_empty() {
    const uint8_t data[] = "";
    auto res = decode_base64(data, 0);
    assert(res.empty());
}

void test_base64_invalid_char() {
    const uint8_t data[] = "Y@Jj";
    auto res = decode_base64(data, 4);
    (void)res; // no crash
}

void test_base64_long_decode() {
    std::string input = "TG9yZW0gaXBzdW0gZG9sb3Igc2l0IGFtZXQsIGNvbnNlY3RldHVyIGFkaXBpc2NpbmcgZWxpdC4=";
    const uint8_t* data = reinterpret_cast<const uint8_t*>(input.data());
    auto res = decode_base64(data, input.size());
    std::string s(res.begin(), res.end());
    assert(s.find("Lorem ipsum") != std::string::npos);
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

void test_qp_lf_only_break() {
    const uint8_t data[] = "a=\nb";
    auto res = decode_quoted_printable(data, 4);
    std::string s(res.begin(), res.end());
    assert(s == "ab");
}

void test_qp_underscore_pass() {
    const uint8_t data[] = "a_b";
    auto res = decode_quoted_printable(data, 3);
    std::string s(res.begin(), res.end());
    assert(s == "a_b");
}

void test_qp_empty() {
    auto res = decode_quoted_printable(nullptr, 0);
    assert(res.empty());
}

void test_parse_encoding_header() {
    assert(parse_encoding_header("base64") == transfer_encoding_type::BASE64);
    assert(parse_encoding_header("quoted-printable") == transfer_encoding_type::QUOTED_PRINTABLE);
    assert(parse_encoding_header("7bit") == transfer_encoding_type::SEVEN_BIT);
    assert(parse_encoding_header("8bit") == transfer_encoding_type::EIGHT_BIT);
    assert(parse_encoding_header("binary") == transfer_encoding_type::BINARY);
    assert(parse_encoding_header("unknown") == transfer_encoding_type::UNKNOWN);
}

void test_decode_transfer_base64() {
    const uint8_t data[] = "YQ==";
    auto res = decode_transfer_encoding(transfer_encoding_type::BASE64, data, 4);
    std::string s(res.begin(), res.end());
    assert(s == "a");
}

void test_decode_transfer_qp() {
    const uint8_t data[] = "Hello=20World";
    auto res = decode_transfer_encoding(transfer_encoding_type::QUOTED_PRINTABLE, data, 13);
    std::string s(res.begin(), res.end());
    assert(s == "Hello World");
}

void test_decode_transfer_7bit() {
    const uint8_t data[] = "plain";
    auto res = decode_transfer_encoding(transfer_encoding_type::SEVEN_BIT, data, 5);
    std::string s(res.begin(), res.end());
    assert(s == "plain");
}

int main() {
    test_base64_decode_basic();
    test_base64_with_padding();
    test_base64_whitespace();
    test_base64_empty();
    test_base64_invalid_char();
    test_base64_long_decode();
    test_qp_decode_basic();
    test_qp_soft_break();
    test_qp_lf_only_break();
    test_qp_underscore_pass();
    test_qp_empty();
    test_parse_encoding_header();
    test_decode_transfer_base64();
    test_decode_transfer_qp();
    test_decode_transfer_7bit();
    std::cout << "All encoding tests passed.\n";
    return 0;
}