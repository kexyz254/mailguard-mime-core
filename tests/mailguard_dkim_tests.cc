// mailguard_dkim_tests.cc – DKIM signature parsing edge cases
#include "mailguard/dkim_signature_parser.h"
#include <cassert>
#include <iostream>
#include <string>

using namespace mailguard;

void test_minimal_signature() {
    auto sig = parse_dkim_signature("v=1; a=rsa-sha256; d=example.com; s=selector; h=from:to:subject; b=base64...");
    assert(sig.domain == "example.com");
    assert(sig.selector == "selector");
    assert(sig.algorithm == "rsa-sha256");
    assert(sig.signed_headers.size() == 3);
}

void test_folded_signature() {
    std::string folded = "v=1;\r\n a=rsa-sha1;\r\n d=example.com;\r\n s=selector;\r\n h=from:to;\r\n b=abcd";
    auto sig = parse_dkim_signature(folded);
    assert(sig.algorithm == "rsa-sha1");
    assert(sig.signed_headers.size() == 2);
}

void test_missing_tags() {
    auto sig = parse_dkim_signature("v=1; d=example.com");
    assert(sig.domain == "example.com");
    assert(sig.selector.empty());
}

void test_empty_input() {
    auto sig = parse_dkim_signature("");
    assert(sig.domain.empty());
}

void test_case_insensitive() {
    auto sig = parse_dkim_signature("V=1; A=rsa-sha256; D=EXAMPLE.COM; S=SEL; H=FROM; B=xxx");
    assert(sig.domain == "EXAMPLE.COM");
    assert(sig.algorithm == "rsa-sha256");
}

void test_extra_whitespace() {
    auto sig = parse_dkim_signature("  v=1;   a=rsa ;  d=example.com  ; s=sel ; h=from ; b=xxx ");
    assert(sig.domain == "example.com");
}

void test_signed_headers_with_spaces() {
    auto sig = parse_dkim_signature("h=from : to : subject");
    assert(sig.signed_headers.size() == 3);
    assert(sig.signed_headers[0] == "from");
    assert(sig.signed_headers[1] == "to");
    assert(sig.signed_headers[2] == "subject");
}

void test_quoted_value() {
    // DKIM doesn't use quotes, but we should handle them gracefully
    auto sig = parse_dkim_signature("d=\"example.com\"");
    // Should extract the domain without quotes
    assert(sig.domain.find('"') == std::string::npos);
}

void test_trailing_semicolon() {
    auto sig = parse_dkim_signature("v=1; d=example.com;");
    assert(sig.domain == "example.com");
}

void test_unknown_tags() {
    auto sig = parse_dkim_signature("v=1; d=example.com; x=12345; y=unknown; s=sel; b=xxx");
    assert(sig.domain == "example.com");
    assert(sig.selector == "sel");
}

void test_long_signature() {
    std::string b_value(2000, 'A');
    auto sig = parse_dkim_signature("v=1; d=example.com; b=" + b_value);
    assert(sig.domain == "example.com");
    assert(sig.signature == b_value);
}

int main() {
    test_minimal_signature();
    test_folded_signature();
    test_missing_tags();
    test_empty_input();
    test_case_insensitive();
    test_extra_whitespace();
    test_signed_headers_with_spaces();
    test_quoted_value();
    test_trailing_semicolon();
    test_unknown_tags();
    test_long_signature();
    std::cout << "All DKIM tests passed.\n";
    return 0;
}