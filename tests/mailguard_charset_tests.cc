#include "mailguard/charset_converter.h"
#include <cassert>
#include <iostream>
#include <string>
#include <vector>

using namespace mailguard;

void test_utf8_valid() {
    const uint8_t valid[] = {0x48, 0xC3, 0xA9, 0x6C, 0x6C, 0x6F}; // H\303\251llo
    assert(is_valid_utf8(valid, 6));
}

void test_utf8_invalid() {
    const uint8_t invalid[] = {0xC0, 0x80}; // overlong
    assert(!is_valid_utf8(invalid, 2));
}

void test_utf8_truncated() {
    const uint8_t truncated[] = {0xC3};
    assert(!is_valid_utf8(truncated, 1));
}

void test_normalise_label() {
    assert(normalise_charset_label("utf8") == "UTF-8");
    assert(normalise_charset_label("LATIN1") == "ISO-8859-1");
    assert(normalise_charset_label("unknown") == "unknown");
}

void test_ascii_compatible() {
    assert(is_ascii_compatible("UTF-8"));
    assert(is_ascii_compatible("iso-8859-1"));
    assert(!is_ascii_compatible("UTF-16"));
}

void test_supported_charsets() {
    auto list = supported_charsets();
    assert(!list.empty());
}

int main() {
    test_utf8_valid();
    test_utf8_invalid();
    test_utf8_truncated();
    test_normalise_label();
    test_ascii_compatible();
    test_supported_charsets();
    std::cout << "All charset converter tests passed.\n";
    return 0;
}
