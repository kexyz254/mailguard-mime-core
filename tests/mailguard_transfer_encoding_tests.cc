// mailguard_transfer_encoding_tests.cc – Comprehensive transfer encoding tests
#include "mailguard/transfer_encoding.h"
#include "mailguard/base64_decoder.h"
#include "mailguard/quoted_printable.h"
#include <cassert>
#include <iostream>
#include <string>
#include <vector>

using namespace mailguard;

void test_base64_rfc4648_vectors() {
    // RFC 4648 test vectors
    auto res1 = decode_base64(reinterpret_cast<const uint8_t*>(""), 0);
    assert(res1.empty());

    auto res2 = decode_base64(reinterpret_cast<const uint8_t*>("Zg=="), 4);
    assert(std::string(res2.begin(), res2.end()) == "f");

    auto res3 = decode_base64(reinterpret_cast<const uint8_t*>("Zm8="), 4);
    assert(std::string(res3.begin(), res3.end()) == "fo");

    auto res4 = decode_base64(reinterpret_cast<const uint8_t*>("Zm9v"), 4);
    assert(std::string(res4.begin(), res4.end()) == "foo");

    auto res5 = decode_base64(reinterpret_cast<const uint8_t*>("Zm9vYg=="), 8);
    assert(std::string(res5.begin(), res5.end()) == "foob");

    auto res6 = decode_base64(reinterpret_cast<const uint8_t*>("Zm9vYmE="), 8);
    assert(std::string(res6.begin(), res6.end()) == "fooba");

    auto res7 = decode_base64(reinterpret_cast<const uint8_t*>("Zm9vYmFy"), 8);
    assert(std::string(res7.begin(), res7.end()) == "foobar");
}

void test_base64_whitespace_mixed() {
    const uint8_t data[] = "YW\r\n Jj\r\n";
    auto res = decode_base64(data, sizeof(data)-1);
    assert(std::string(res.begin(), res.end()) == "abc");
}

void test_base64_invalid_returns_partial() {
    const uint8_t data[] = "YWJj@";
    auto res = decode_base64(data, 5);
    // Should stop at invalid char, returning partial "abc"
    assert(std::string(res.begin(), res.end()) == "abc");
}

void test_qp_full_spec() {
    const uint8_t data[] = "=48=65=6C=6C=6F=20=57=6F=72=6C=64";
    auto res = decode_quoted_printable(data, sizeof(data)-1);
    assert(std::string(res.begin(), res.end()) == "Hello World");
}

void test_qp_soft_line_breaks() {
    const uint8_t data[] = "This is a=\r\n long line=\r\n continued";
    auto res = decode_quoted_printable(data, sizeof(data)-1);
    assert(std::string(res.begin(), res.end()) == "This is a long line continued");
}

void test_qp_equals_sign_preservation() {
    const uint8_t data[] = "a=b";
    auto res = decode_quoted_printable(data, 3);
    // '=b' is not a valid hex pair, so '=' is preserved
    assert(std::string(res.begin(), res.end()) == "a=b");
}

void test_transfer_encoding_7bit_passthrough() {
    const uint8_t data[] = "plain text";
    auto res = decode_transfer_encoding(transfer_encoding_type::SEVEN_BIT, data, 10);
    assert(std::string(res.begin(), res.end()) == "plain text");
}

void test_transfer_encoding_8bit_passthrough() {
    const uint8_t data[] = {0x80, 0x81, 0x82};
    auto res = decode_transfer_encoding(transfer_encoding_type::EIGHT_BIT, data, 3);
    assert(res.size() == 3);
    assert(res[0] == 0x80);
}

void test_parse_encoding_all_values() {
    assert(parse_encoding_header("base64") == transfer_encoding_type::BASE64);
    assert(parse_encoding_header("BASE64") == transfer_encoding_type::BASE64);
    assert(parse_encoding_header("quoted-printable") == transfer_encoding_type::QUOTED_PRINTABLE);
    assert(parse_encoding_header("7bit") == transfer_encoding_type::SEVEN_BIT);
    assert(parse_encoding_header("8bit") == transfer_encoding_type::EIGHT_BIT);
    assert(parse_encoding_header("binary") == transfer_encoding_type::BINARY);
    assert(parse_encoding_header("x-unknown") == transfer_encoding_type::UNKNOWN);
}

void test_base64_padding_variations() {
    auto r1 = decode_base64(reinterpret_cast<const uint8_t*>("YQ=="), 4);
    assert(std::string(r1.begin(), r1.end()) == "a");
    auto r2 = decode_base64(reinterpret_cast<const uint8_t*>("YQI="), 4);
    assert(std::string(r2.begin(), r2.end()) == "a\x02");
}

void test_qp_lowercase_hex() {
    const uint8_t data[] = "=0a";
    auto res = decode_quoted_printable(data, 3);
    assert(res.size() == 1);
    assert(res[0] == '\n');
}

int main() {
    test_base64_rfc4648_vectors();
    test_base64_whitespace_mixed();
    test_base64_invalid_returns_partial();
    test_qp_full_spec();
    test_qp_soft_line_breaks();
    test_qp_equals_sign_preservation();
    test_transfer_encoding_7bit_passthrough();
    test_transfer_encoding_8bit_passthrough();
    test_parse_encoding_all_values();
    test_base64_padding_variations();
    test_qp_lowercase_hex();
    std::cout << "All transfer encoding tests passed.\n";
    return 0;
}