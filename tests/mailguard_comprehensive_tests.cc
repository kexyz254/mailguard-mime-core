// mailguard_comprehensive_tests.cc - Extensive tests for all modules

#include "mailguard/rfc822_header.h"
#include "mailguard/message_parser.h"
#include "mailguard/multipart_parser.h"
#include "mailguard/address_parser.h"
#include "mailguard/transfer_encoding.h"
#include "mailguard/base64_decoder.h"
#include "mailguard/quoted_printable.h"
#include "mailguard/header_params.h"
#include "mailguard/mime_encoded_word.h"
#include "mailguard/mime_date_parser.h"
#include "mailguard/message_id_parser.h"
#include "mailguard/dkim_signature_parser.h"
#include "mailguard/mime_type_utils.h"
#include "mailguard/content_disposition.h"
#include "mailguard/rfc2231_parameter_parser.h"
#include "mailguard/security_policy.h"
#include <cassert>
#include <iostream>
#include <string>
#include <vector>

using namespace mailguard;

void test_parse_all_headers() {
    std::string raw = "From: a@b.com\r\nTo: c@d.com\r\nSubject: Hi\r\n\r\nBody";
    byte_view input(reinterpret_cast<const uint8_t*>(raw.data()), raw.size());
    auto [headers, body] = rfc822_header::parse_all(input);
    assert(headers.size() == 3);
    assert(headers[0].name == "from");
    assert(headers[1].name == "to");
    assert(headers[2].name == "subject");
    assert(body.size() > 0);
    assert(body[0] == 'B');
}

void test_parse_all_unfolding() {
    std::string raw = "Received: from a\r\n by b\r\n\twith c\r\nX-Test: value\r\n\r\n";
    byte_view input(reinterpret_cast<const uint8_t*>(raw.data()), raw.size());
    auto [headers, body] = rfc822_header::parse_all(input);
    assert(headers.size() == 2);
    assert(headers[0].name == "received");
    assert(headers[0].body.find("from a") != std::string::npos);
    assert(headers[0].body.find("by b") != std::string::npos);
    assert(headers[0].body.find("with c") != std::string::npos);
}

void test_full_message_multipart() {
    std::string raw =
        "From: sender@example.com\r\n"
        "To: recipient@example.com\r\n"
        "Subject: Multipart test\r\n"
        "Content-Type: multipart/mixed; boundary=\"abc123\"\r\n"
        "\r\n"
        "Preamble text\r\n"
        "--abc123\r\n"
        "Content-Type: text/plain\r\n"
        "Content-Transfer-Encoding: base64\r\n"
        "\r\n"
        "SGVsbG8gV29ybGQ=\r\n"
        "--abc123\r\n"
        "Content-Type: application/octet-stream; name=file.bin\r\n"
        "Content-Disposition: attachment; filename=file.bin\r\n"
        "Content-Transfer-Encoding: base64\r\n"
        "\r\n"
        "AAECAwQFBgcICQoLDA0ODxAREhMUFRYXGBkaGxwdHh8=\r\n"
        "--abc123--\r\n";

    byte_view input(reinterpret_cast<const uint8_t*>(raw.data()), raw.size());
    parsed_message msg = parse_message(input);
    assert(msg.headers.size() == 4);
    assert(msg.root_part.is_multipart);
    assert(msg.root_part.sub_parts.size() == 2);
    // First part should have decoded body "Hello World"
    std::string part1(reinterpret_cast<const char*>(msg.root_part.sub_parts[0]->body.data()),
                      msg.root_part.sub_parts[0]->body.size());
    assert(part1 == "Hello World");
}

void test_encoded_word_subject() {
    std::string raw = "Subject: =?UTF-8?Q?H=C3=A9llo?=\r\n\r\n";
    byte_view input(reinterpret_cast<const uint8_t*>(raw.data()), raw.size());
    auto h = rfc822_header::parse_one(input);
    assert(h.has_value());
    // The decoded subject should contain "Héllo"
    assert(h->first.body.find("Héllo") != std::string::npos);
}

void test_date_parser_rfc5322() {
    auto dt = parse_date_header("Thu, 01 Jan 2025 12:00:00 +0000");
    assert(dt.has_value());
    assert(dt->day == 1);
    assert(dt->month == 1);
    assert(dt->year == 2025);
    assert(dt->hour == 12);
    assert(dt->minute == 0);
    assert(dt->second == 0);
    assert(dt->tz_offset_minutes == 0);
}

void test_date_parser_obs_zone() {
    auto dt = parse_date_header("01 Jan 2025 12:00:00 EST");
    assert(dt.has_value());
    assert(dt->tz_offset_minutes == -300);
}

void test_message_id_parser() {
    auto mid = parse_message_id("<abc123@example.com>");
    assert(mid.has_value());
    assert(mid->id == "abc123");
    assert(mid->domain == "example.com");
}

void test_dkim_signature_parser() {
    std::string dkim = "v=1; a=rsa-sha256; d=example.com; s=selector1; h=from:to:subject; bh=...; b=...";
    auto sig = parse_dkim_signature(dkim);
    assert(sig.domain == "example.com");
    assert(sig.selector == "selector1");
    assert(sig.algorithm == "rsa-sha256");
    assert(sig.signed_headers.size() == 3);
    assert(sig.signed_headers[0] == "from");
    assert(sig.signed_headers[1] == "to");
    assert(sig.signed_headers[2] == "subject");
}

void test_mime_type_normalise() {
    assert(normalise_mime_type("text/HTML; charset=utf-8") == "text/html");
    assert(is_multipart_type("multipart/mixed"));
    assert(!is_multipart_type("text/plain"));
}

void test_content_disposition_attachment() {
    auto disp = parse_content_disposition("attachment; filename=test.pdf");
    assert(disp.type == disposition_type::ATTACHMENT);
    assert(disp.params.size() == 1);
    assert(disp.params[0].first == "filename");
    assert(disp.params[0].second == "test.pdf");
}

void test_rfc2231_continuation() {
    std::vector<std::pair<std::string, std::string>> raw = {
        {"filename*0*", "utf-8''foo%20"},
        {"filename*1*", "bar"}
    };
    auto combined = combine_rfc2231_params(raw);
    assert(combined.size() == 1);
    assert(combined[0].first == "filename");
    assert(combined[0].second == "foo bar");
}

void test_address_parser_list() {
    auto addrs = parse_address_list("alice@a.com, Bob <bob@b.com>");
    assert(addrs.size() == 2);
    assert(addrs[0].mailboxes[0].local_part == "alice");
    assert(addrs[1].mailboxes[0].display_name == "Bob");
    assert(addrs[1].mailboxes[0].local_part == "bob");
}

void test_base64_decode_long() {
    std::string b64 = "VGhpcyBpcyBhIHRlc3Qgb2YgdGhlIGVtZXJnZW5jeSBicm9hZGNhc3Qgc3lzdGVtLg==";
    auto res = decode_base64(reinterpret_cast<const uint8_t*>(b64.data()), b64.size());
    std::string s(res.begin(), res.end());
    assert(s.find("emergency") != std::string::npos);
}

void test_quoted_printable_multiline() {
    std::string qp = "Line one=\r\n line two=\r\n line three";
    auto res = decode_quoted_printable(reinterpret_cast<const uint8_t*>(qp.data()), qp.size());
    std::string s(res.begin(), res.end());
    assert(s == "Line one line two line three");
}

int main() {
    test_parse_all_headers();
    test_parse_all_unfolding();
    test_full_message_multipart();
    test_encoded_word_subject();
    test_date_parser_rfc5322();
    test_date_parser_obs_zone();
    test_message_id_parser();
    test_dkim_signature_parser();
    test_mime_type_normalise();
    test_content_disposition_attachment();
    test_rfc2231_continuation();
    test_address_parser_list();
    test_base64_decode_long();
    test_quoted_printable_multiline();
    std::cout << "All comprehensive tests passed.\n";
    return 0;
}