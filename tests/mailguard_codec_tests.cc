// mailguard_codec_tests.cc – Tests for RFC 2047 codec and charset aliases
#include "mailguard/mime_header_codec.h"
#include "mailguard/charset_alias_table.h"
#include <cassert>
#include <iostream>
#include <string>
#include <vector>

using namespace mailguard;

void test_decode_simple_q() {
    auto words = decode_header("=?UTF-8?Q?Hello_World?=");
    assert(words.size() == 1);
    assert(words[0].text == "Hello World");
    assert(words[0].charset == "UTF-8");
}

void test_decode_simple_b() {
    auto words = decode_header("=?UTF-8?B?SGVsbG8gV29ybGQ=?=");
    assert(words.size() == 1);
    assert(words[0].text == "Hello World");
}

void test_decode_multiple() {
    auto words = decode_header("=?UTF-8?Q?=C3=A9?= =?UTF-8?Q?=C3=A0?=");
    assert(words.size() == 2);
}

void test_encode_word_ascii() {
    assert(encode_word("Hello") == "Hello");
}

void test_encode_word_utf8_b() {
    std::string encoded = encode_word("Héllo", "UTF-8", mime_encoding::B);
    assert(encoded.find("=?UTF-8?B?") == 0);
    assert(encoded.back() == '=' && encoded[encoded.size()-2] == '?');
}

void test_encode_phrase() {
    std::string phrase = "Héllo Wörld";
    std::string encoded = encode_phrase(phrase);
    assert(encoded.find("=?UTF-8?") != std::string::npos);
    // Should have two encoded words
    assert(encoded.find("=?") != encoded.rfind("=?"));
}

void test_charset_alias() {
    assert(resolve_charset_alias("latin1") == "ISO-8859-1");
    assert(resolve_charset_alias("utf8") == "UTF-8");
    assert(resolve_charset_alias("ascii") == "US-ASCII");
    assert(resolve_charset_alias("shift_jis") == "SHIFT_JIS");
    assert(resolve_charset_alias("unknown-xxx") == "unknown-xxx");
}

int main() {
    test_decode_simple_q();
    test_decode_simple_b();
    test_decode_multiple();
    test_encode_word_ascii();
    test_encode_word_utf8_b();
    test_encode_phrase();
    test_charset_alias();
    std::cout << "All codec and charset tests passed.\n";
    return 0;
}
