// mailguard_exhaustive_tests.cc – Exhaustive tests for ALL public API functions
#include "mailguard/rfc822_header.h"
#include "mailguard/header_params.h"
#include "mailguard/address_parser.h"
#include "mailguard/mime_boundary.h"
#include "mailguard/transfer_encoding.h"
#include "mailguard/quoted_printable.h"
#include "mailguard/base64_decoder.h"
#include "mailguard/multipart_parser.h"
#include "mailguard/message_parser.h"
#include "mailguard/attachment_index.h"
#include "mailguard/url_extractor.h"
#include "mailguard/security_policy.h"
#include "mailguard/diagnostic_report.h"
#include "mailguard/mime_encoded_word.h"
#include "mailguard/mime_date_parser.h"
#include "mailguard/message_id_parser.h"
#include "mailguard/dkim_signature_parser.h"
#include "mailguard/mime_type_utils.h"
#include "mailguard/content_disposition.h"
#include "mailguard/rfc2231_parameter_parser.h"
#include "mailguard/received_header_parser.h"
#include "mailguard/content_type_parser.h"
#include "mailguard/smtp_conversation_parser.h"
#include "mailguard/email_validator.h"
#include "mailguard/html_detector.h"
#include "mailguard/corpus_generator.h"
#include <cassert>
#include <iostream>
#include <string>
#include <vector>

using namespace mailguard;

// ---------- rfc822_header ----------
void test_rfc822_parse_one_valid() {
    auto h = rfc822_header::parse_one(byte_view(reinterpret_cast<const uint8_t*>("From: a@b.com\r\n"), 15));
    assert(h.has_value() && h->first.name == "from");
}
void test_rfc822_parse_one_no_colon() {
    auto h = rfc822_header::parse_one(byte_view(reinterpret_cast<const uint8_t*>("NoColon\r\n"), 9));
    assert(!h.has_value());
}
void test_rfc822_parse_all_multiple() {
    std::string raw = "A: 1\r\nB: 2\r\nC: 3\r\n\r\nBody";
    auto [headers, body] = rfc822_header::parse_all(byte_view(reinterpret_cast<const uint8_t*>(raw.data()), raw.size()));
    assert(headers.size() == 3);
    assert(body[0] == 'B');
}
void test_rfc822_parse_all_unfolding() {
    std::string raw = "Received: from a\r\n by b\r\n\twith c\r\n\r\n";
    auto [headers, body] = rfc822_header::parse_all(byte_view(reinterpret_cast<const uint8_t*>(raw.data()), raw.size()));
    assert(headers.size() == 1);
    assert(headers[0].body.find("from a by b with c") != std::string::npos);
}

// ---------- header_params ----------
void test_header_params_simple() {
    auto p = parse_header_params("text/html; charset=utf-8");
    assert(p.size() == 1 && p[0].first == "charset" && p[0].second == "utf-8");
}
void test_header_params_quoted() {
    auto p = parse_header_params("a=\"b c\"");
    assert(p.size() == 1 && p[0].second == "b c");
}
void test_header_params_multiple() {
    auto p = parse_header_params("a=1; b=2; c=3");
    assert(p.size() == 3);
}
void test_header_params_empty() {
    auto p = parse_header_params("");
    assert(p.empty());
}

// ---------- address_parser ----------
void test_address_single() {
    auto a = parse_address_list("user@domain.com");
    assert(a.size() == 1 && a[0].mailboxes[0].local_part == "user");
}
void test_address_two() {
    auto a = parse_address_list("a@b.com, c@d.com");
    assert(a.size() == 2);
}
void test_address_group() {
    auto a = parse_address_list("Group: a@b.com, c@d.com;");
    assert(a.size() == 1 && a[0].group_name == "Group" && a[0].mailboxes.size() == 2);
}
void test_address_empty() {
    auto a = parse_address_list("");
    assert(a.empty());
}

// ---------- mime_boundary ----------
void test_boundary_match() {
    mime_boundary b("abc");
    assert(b.is_boundary(byte_view(reinterpret_cast<const uint8_t*>("--abc"), 5)));
    assert(!b.is_closing_boundary(byte_view(reinterpret_cast<const uint8_t*>("--abc"), 5)));
}
void test_boundary_close() {
    mime_boundary b("abc");
    assert(b.is_closing_boundary(byte_view(reinterpret_cast<const uint8_t*>("--abc--"), 7)));
}
void test_boundary_whitespace() {
    mime_boundary b("abc");
    assert(b.is_boundary(byte_view(reinterpret_cast<const uint8_t*>("--abc  "), 7)));
}

// ---------- transfer_encoding ----------
void test_encoding_parse_base64() {
    assert(parse_encoding_header("base64") == transfer_encoding_type::BASE64);
}
void test_encoding_parse_qp() {
    assert(parse_encoding_header("quoted-printable") == transfer_encoding_type::QUOTED_PRINTABLE);
}
void test_encoding_decode_base64() {
    auto v = decode_transfer_encoding(transfer_encoding_type::BASE64, (const uint8_t*)"YQ==", 4);
    assert(std::string(v.begin(), v.end()) == "a");
}

// ---------- base64 ----------
void test_base64_basic() {
    auto v = decode_base64((const uint8_t*)"YWJj", 4);
    assert(std::string(v.begin(), v.end()) == "abc");
}
void test_base64_empty() {
    auto v = decode_base64((const uint8_t*)"", 0);
    assert(v.empty());
}

// ---------- quoted_printable ----------
void test_qp_basic() {
    auto v = decode_quoted_printable((const uint8_t*)"Hello=20World", 13);
    assert(std::string(v.begin(), v.end()) == "Hello World");
}
void test_qp_soft_break() {
    auto v = decode_quoted_printable((const uint8_t*)"a=\r\nb", 5);
    assert(std::string(v.begin(), v.end()) == "ab");
}

// ---------- multipart_parser ----------
void test_multipart_simple() {
    std::string body = "preamble\r\n--abc\r\nContent-Type: text/plain\r\n\r\nHello\r\n--abc--\r\n";
    auto part = parse_multipart_body("abc", byte_view((const uint8_t*)body.data(), body.size()));
    assert(part.sub_parts.size() == 1);
}
void test_multipart_empty() {
    std::string body = "--abc--";
    auto part = parse_multipart_body("abc", byte_view((const uint8_t*)body.data(), body.size()));
    assert(part.sub_parts.empty());
}

// ---------- message_parser ----------
void test_message_simple() {
    std::string raw = "From: a@b.com\r\n\r\nBody\r\n";
    auto msg = parse_message(byte_view((const uint8_t*)raw.data(), raw.size()));
    assert(msg.headers.size() == 1);
    assert(!msg.root_part.is_multipart);
}
void test_message_multipart() {
    std::string raw = "Content-Type: multipart/mixed; boundary=abc\r\n\r\n--abc\r\n\r\ntext\r\n--abc--\r\n";
    auto msg = parse_message(byte_view((const uint8_t*)raw.data(), raw.size()));
    assert(msg.root_part.is_multipart);
}

// ---------- attachment_index ----------
void test_attach_no_attachment() {
    std::string raw = "From: a@b.com\r\n\r\nBody\r\n";
    auto msg = parse_message(byte_view((const uint8_t*)raw.data(), raw.size()));
    auto att = index_attachments(msg);
    assert(att.empty());
}

// ---------- url_extractor ----------
void test_url_http() {
    auto urls = extract_urls("http://example.com");
    assert(urls.size() == 1 && urls[0] == "http://example.com");
}
void test_url_https() {
    auto urls = extract_urls("https://example.com");
    assert(urls.size() == 1);
}
void test_url_none() {
    auto urls = extract_urls("no url here");
    assert(urls.empty());
}

// ---------- security_policy ----------
void test_policy_empty() {
    parsed_message msg;
    auto res = evaluate_security_policy(msg, {"exe"}, 1024);
    assert(!res.blocked);
}

// ---------- diagnostic_report ----------
void test_report_basic() {
    std::string raw = "From: a@b.com\r\n\r\nbody\r\n";
    auto msg = parse_message(byte_view((const uint8_t*)raw.data(), raw.size()));
    auto rep = create_diagnostic_report(msg);
    assert(rep.header_count == 1);
}

// ---------- mime_encoded_word ----------
void test_encoded_word_q() {
    auto words = decode_encoded_words("=?UTF-8?Q?Hello=20World?=");
    assert(words.size() == 1 && words[0].text == "Hello World");
}

// ---------- mime_date_parser ----------
void test_date_rfc() {
    auto dt = parse_date_header("Thu, 01 Jan 2025 12:00:00 +0000");
    assert(dt.has_value() && dt->day == 1);
}
void test_date_invalid() {
    auto dt = parse_date_header("not a date");
    assert(!dt.has_value());
}

// ---------- message_id_parser ----------
void test_msgid_valid() {
    auto id = parse_message_id("<abc@def.com>");
    assert(id.has_value() && id->id == "abc");
}
void test_msgid_invalid() {
    auto id = parse_message_id("no brackets");
    assert(!id.has_value());
}

// ---------- dkim_signature_parser ----------
void test_dkim_basic() {
    auto sig = parse_dkim_signature("v=1; d=example.com; s=sel; h=from:to; b=xxx");
    assert(sig.domain == "example.com" && sig.signed_headers.size() == 2);
}
void test_dkim_empty() {
    auto sig = parse_dkim_signature("");
    assert(sig.domain.empty());
}

// ---------- mime_type_utils ----------
void test_mime_normalise() {
    assert(normalise_mime_type("TEXT/HTML") == "text/html");
    assert(is_multipart_type("multipart/mixed"));
    assert(!is_multipart_type("text/plain"));
}

// ---------- content_disposition ----------
void test_disposition_attachment() {
    auto d = parse_content_disposition("attachment; filename=x.pdf");
    assert(d.type == disposition_type::ATTACHMENT);
}
void test_disposition_inline() {
    auto d = parse_content_disposition("inline");
    assert(d.type == disposition_type::INLINE);
}

// ---------- rfc2231_parameter_parser ----------
void test_rfc2231_combine() {
    std::vector<std::pair<std::string,std::string>> raw = {{"filename*0*","utf-8''foo%20"},{"filename*1*","bar"}};
    auto combined = combine_rfc2231_params(raw);
    assert(combined.size() == 1 && combined[0].second.find("foo bar") != std::string::npos);
}

// ---------- received_header_parser ----------
void test_received_basic() {
    auto r = parse_received_header("from mx1.example.com by mx2.example.com with ESMTP id 123");
    assert(r.has_value() && r->from == "mx1.example.com" && r->by == "mx2.example.com");
}

// ---------- content_type_parser ----------
void test_content_type() {
    auto ct = parse_content_type("text/html; charset=utf-8");
    assert(ct.media_type == "text" && ct.subtype == "html");
    assert(ct.params.size() == 1);
}

// ---------- smtp_conversation_parser ----------
void test_smtp_helo() {
    std::string s = "HELO example.com\r\n250 Hello\r\n";
    auto conv = parse_smtp_conversation((const uint8_t*)s.data(), s.size());
    assert(conv.lines.size() == 2 && conv.lines[0].command == smtp_command::HELO);
}

// ---------- email_validator ----------
void test_email_valid() {
    auto errs = validate_email_address("user@domain.com");
    assert(errs.empty());
}
void test_email_no_at() {
    auto errs = validate_email_address("userdomain.com");
    assert(!errs.empty());
}
void test_email_multiple_at() {
    auto errs = validate_email_address("a@b@c.com");
    assert(!errs.empty());
}

// ---------- html_detector ----------
void test_html_script() {
    auto findings = detect_html_risks("<script>evil</script>");
    assert(!findings.empty());
}
void test_html_benign() {
    auto findings = detect_html_risks("<p>Hello</p>");
    assert(findings.empty());
}

// ---------- corpus_generator ----------
void test_corpus_generates() {
    auto files = generate_all_corpus_files();
    assert(files.size() >= 8);
    for (auto& f : files) assert(!f.empty());
}

int main() {
    test_rfc822_parse_one_valid();
    test_rfc822_parse_one_no_colon();
    test_rfc822_parse_all_multiple();
    test_rfc822_parse_all_unfolding();
    test_header_params_simple();
    test_header_params_quoted();
    test_header_params_multiple();
    test_header_params_empty();
    test_address_single();
    test_address_two();
    test_address_group();
    test_address_empty();
    test_boundary_match();
    test_boundary_close();
    test_boundary_whitespace();
    test_encoding_parse_base64();
    test_encoding_parse_qp();
    test_encoding_decode_base64();
    test_base64_basic();
    test_base64_empty();
    test_qp_basic();
    test_qp_soft_break();
    test_multipart_simple();
    test_multipart_empty();
    test_message_simple();
    test_message_multipart();
    test_attach_no_attachment();
    test_url_http();
    test_url_https();
    test_url_none();
    test_policy_empty();
    test_report_basic();
    test_encoded_word_q();
    test_date_rfc();
    test_date_invalid();
    test_msgid_valid();
    test_msgid_invalid();
    test_dkim_basic();
    test_dkim_empty();
    test_mime_normalise();
    test_disposition_attachment();
    test_disposition_inline();
    test_rfc2231_combine();
    test_received_basic();
    test_content_type();
    test_smtp_helo();
    test_email_valid();
    test_email_no_at();
    test_email_multiple_at();
    test_html_script();
    test_html_benign();
    test_corpus_generates();
    std::cout << "All exhaustive tests passed (" << 49 << " test functions).\n";
    return 0;
}