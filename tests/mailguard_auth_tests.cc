// mailguard_auth_tests.cc – Tests for DKIM hashing, SPF, DMARC
#include "mailguard/dkim_body_hasher.h"
#include "mailguard/spf_record_parser.h"
#include "mailguard/dmarc_record_parser.h"
#include <cassert>
#include <iostream>
#include <string>

using namespace mailguard;

void test_dkim_simple() {
    std::string body = "Hello world\r\n";
    auto hash = dkim_hash_body(body, dkim_canon::SIMPLE);
    assert(hash.size() == 32);
    auto hex = dkim_body_hash_hex(body, dkim_canon::SIMPLE);
    assert(hex.size() == 64);
}

void test_dkim_relaxed() {
    std::string body = "Hello   world  \r\n";
    auto hex = dkim_body_hash_hex(body, dkim_canon::RELAXED);
    assert(hex.size() == 64);
}

void test_dkim_empty_body() {
    std::string body = "";
    auto hash = dkim_hash_body(body, dkim_canon::SIMPLE);
    assert(hash.size() == 32);
}

void test_spf_simple() {
    auto terms = parse_spf_record("v=spf1 mx -all");
    assert(terms.size() == 2);
    assert(terms[0].mechanism == spf_mechanism::MX);
    assert(terms[1].mechanism == spf_mechanism::ALL);
    assert(terms[1].qualifier == spf_qualifier::FAIL);
    assert(validate_spf_syntax("v=spf1 mx -all"));
}

void test_spf_include() {
    auto terms = parse_spf_record("v=spf1 include:_spf.example.com ~all");
    assert(terms.size() == 2);
    assert(terms[0].mechanism == spf_mechanism::INCLUDE);
    assert(terms[0].value == "_spf.example.com");
}

void test_spf_invalid() {
    assert(!validate_spf_syntax("v=spf1 mx")); // missing "all"
    assert(!validate_spf_syntax("invalid"));
}

void test_dmarc_basic() {
    auto rec = parse_dmarc_record("v=DMARC1; p=reject; rua=mailto:dmarc@example.com");
    assert(rec.policy == "reject");
    assert(rec.rua == "mailto:dmarc@example.com");
    assert(is_dmarc_valid(rec));
}

void test_dmarc_optional() {
    auto rec = parse_dmarc_record("v=DMARC1; p=quarantine; sp=none; pct=50; adkim=s; aspf=s");
    assert(rec.policy == "quarantine");
    assert(rec.subdomain_policy == "none");
    assert(rec.percentage == 50);
    assert(rec.alignment_dkim == "s");
    assert(rec.alignment_spf == "s");
    assert(is_dmarc_valid(rec));
}

void test_dmarc_invalid_policy() {
    dmarc_record rec;
    rec.policy = "unknown";
    assert(!is_dmarc_valid(rec));
}

int main() {
    test_dkim_simple();
    test_dkim_relaxed();
    test_dkim_empty_body();
    test_spf_simple();
    test_spf_include();
    test_spf_invalid();
    test_dmarc_basic();
    test_dmarc_optional();
    test_dmarc_invalid_policy();
    std::cout << "All auth tests passed.\n";
    return 0;
}