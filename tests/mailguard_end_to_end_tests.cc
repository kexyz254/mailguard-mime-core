// mailguard_end_to_end_tests.cc – Full pipeline end-to-end tests
#include "mailguard/message_parser.h"
#include "mailguard/attachment_index.h"
#include "mailguard/url_extractor.h"
#include "mailguard/security_policy.h"
#include "mailguard/diagnostic_report.h"
#include "mailguard/mime_header_codec.h"
#include "mailguard/mime_sniffer.h"
#include "mailguard/email_canonicalizer.h"
#include "mailguard/html_sanitizer.h"
#include "mailguard/received_chain_analyzer.h"
#include "mailguard/charset_converter.h"
#include "mailguard/magic_byte_detector.h"
#include <cassert>
#include <iostream>
#include <string>
#include <vector>
#include <cstring>

using namespace mailguard;

// Helper: create a byte_view from a string literal
byte_view bv(const char* s) { return byte_view(reinterpret_cast<const uint8_t*>(s), strlen(s)); }

void test_full_simple_message() {
    std::string raw = "From: alice@example.com\r\nTo: bob@example.com\r\nSubject: Hello\r\n\r\nHello world.\r\n";
    auto msg = parse_message(bv(raw.c_str()));
    assert(msg.headers.size() == 3);
    assert(!msg.root_part.is_multipart);
    auto report = create_diagnostic_report(msg);
    assert(report.header_count == 3);
    assert(report.attachment_count == 0);
    auto policy = evaluate_security_policy(msg, {"exe"}, 1024);
    assert(!policy.blocked);
}

void test_multipart_with_attachment() {
    std::string raw = 
        "From: sender@example.com\r\n"
        "To: recipient@example.com\r\n"
        "Subject: File\r\n"
        "Content-Type: multipart/mixed; boundary=--abc\r\n"
        "\r\n"
        "----abc\r\n"
        "Content-Type: text/plain\r\n\r\n"
        "See attachment.\r\n"
        "----abc\r\n"
        "Content-Type: application/pdf; name=doc.pdf\r\n"
        "Content-Disposition: attachment; filename=doc.pdf\r\n"
        "Content-Transfer-Encoding: base64\r\n"
        "\r\n"
        "JVBERi0xLjQK\r\n"
        "----abc--\r\n";
    auto msg = parse_message(bv(raw.c_str()));
    assert(msg.root_part.is_multipart);
    auto attachments = index_attachments(msg);
    assert(attachments.size() == 1);
    assert(attachments[0].filename == "doc.pdf");
    assert(attachments[0].mime_type == "application/pdf");
    auto policy = evaluate_security_policy(msg, {"pdf"}, 1000000);
    assert(policy.blocked); // pdf is in blocked list
}

void test_url_extraction_from_body() {
    std::string raw = "From: a@b.com\r\n\r\nVisit http://example.com and https://secure.com for details.\r\n";
    auto msg = parse_message(bv(raw.c_str()));
    std::string body_text(reinterpret_cast<const char*>(msg.root_part.body.data()), msg.root_part.body.size());
    auto urls = extract_urls(body_text);
    assert(urls.size() == 2);
    assert(urls[0] == "http://example.com");
    assert(urls[1] == "https://secure.com");
}

void test_encoded_header_decoding() {
    auto words = decode_header("=?UTF-8?Q?H=C3=A9llo?=");
    assert(words.size() == 1);
    assert(words[0].text == "Héllo");
}

void test_mime_sniffer_magic_overrides() {
    uint8_t png[] = {0x89, 'P', 'N', 'G', '\r', '\n', 0x1A, '\n'};
    auto result = sniff_mime(png, 8, "virus.exe", "application/octet-stream");
    assert(result.mime_type == "image/png");
    assert(result.confidence >= 90);
}

void test_email_canonicalization() {
    assert(canonicalize_email("User.Name+tag@Gmail.com") == "username@gmail.com");
    assert(emails_equivalent("User@Gmail.com", "u.s.e.r@gmail.com"));
}

void test_html_sanitization() {
    std::string dirty = "<script>evil</script><p onclick='bad'>Hello</p>";
    std::string clean = sanitize_html(dirty);
    assert(clean.find("<script>") == std::string::npos);
    assert(clean.find("onclick") == std::string::npos);
    assert(clean.find("<p>") != std::string::npos);
}

void test_received_chain_suspicious() {
    std::vector<std::string> chain = {
        "from mx1.example.com by mx2.example.com",
        "from 192.168.1.1 by mx3.example.com"
    };
    auto hops = analyze_received_chain(chain);
    assert(hops.size() == 2);
    assert(hops[1].is_suspicious);
}

void test_utf8_validation() {
    uint8_t valid[] = {0x48, 0xC3, 0xA9, 0x6C, 0x6C, 0x6F}; // "Héllo"
    assert(is_valid_utf8(valid, 6));
    uint8_t invalid[] = {0xC0, 0x80};
    assert(!is_valid_utf8(invalid, 2));
}

void test_magic_byte_detection() {
    uint8_t pdf[] = {'%','P','D','F','-','1','.','4'};
    assert(detect_mime_by_magic(pdf, 8) == "application/pdf");
    uint8_t unknown[] = {0x00,0x00};
    assert(detect_mime_by_magic(unknown, 2) == "application/octet-stream");
}

int main() {
    test_full_simple_message();
    test_multipart_with_attachment();
    test_url_extraction_from_body();
    test_encoded_header_decoding();
    test_mime_sniffer_magic_overrides();
    test_email_canonicalization();
    test_html_sanitization();
    test_received_chain_suspicious();
    test_utf8_validation();
    test_magic_byte_detection();
    std::cout << "All end-to-end tests passed.\n";
    return 0;
}
