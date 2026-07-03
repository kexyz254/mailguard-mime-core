// mailguard_auto_generated_tests.cc – Exhaustive test coverage for all modules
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
#include "mailguard/dkim_body_hasher.h"
#include "mailguard/spf_record_parser.h"
#include "mailguard/dmarc_record_parser.h"
#include <cassert>
#include <iostream>
#include <string>
#include <vector>

using namespace mailguard;
int main() {
    // rfc822_header
    {
        auto h = rfc822_header::parse_one(byte_view((const uint8_t*)"From: a@b.com\r\n", 15));
        assert(h.has_value() && h->first.name == "from");
    }
    {
        auto h = rfc822_header::parse_one(byte_view((const uint8_t*)"NoColon\r\n", 9));
        assert(!h.has_value());
    }
    {
        std::string raw = "A: 1\r\nB: 2\r\nC: 3\r\n\r\nBody";
        auto [headers, body] = rfc822_header::parse_all(byte_view((const uint8_t*)raw.data(), raw.size()));
        assert(headers.size() == 3 && body[0] == 'B');
    }
    {
        std::string raw = "Received: from a\r\n by b\r\n\twith c\r\n\r\n";
        auto [headers, body] = rfc822_header::parse_all(byte_view((const uint8_t*)raw.data(), raw.size()));
        assert(headers.size() == 1 && headers[0].body.find("from a by b with c") != std::string::npos);
    }
    // header_params
    {
        auto p = parse_header_params("text/html; charset=utf-8");
        assert(p.size() == 1 && p[0].first == "charset" && p[0].second == "utf-8");
    }
    {
        auto p = parse_header_params("a=\"b c\"");
        assert(p.size() == 1 && p[0].second == "b c");
    }
    {
        auto p = parse_header_params("a=1; b=2; c=3");
        assert(p.size() == 3);
    }
    {
        auto p = parse_header_params("");
        assert(p.empty());
    }
    // address_parser
    {
        auto a = parse_address_list("user@domain.com");
        assert(a.size() == 1 && a[0].mailboxes[0].local_part == "user");
    }
    {
        auto a = parse_address_list("a@b.com, c@d.com");
        assert(a.size() == 2);
    }
    {
        auto a = parse_address_list("Group: a@b.com, c@d.com;");
        assert(a.size() == 1 && a[0].group_name == "Group" && a[0].mailboxes.size() == 2);
    }
    {
        auto a = parse_address_list("");
        assert(a.empty());
    }
    // mime_boundary
    {
        mime_boundary b("abc");
        assert(b.is_boundary(byte_view((const uint8_t*)"--abc", 5)));
        assert(!b.is_closing_boundary(byte_view((const uint8_t*)"--abc", 5)));
    }
    {
        mime_boundary b("abc");
        assert(b.is_closing_boundary(byte_view((const uint8_t*)"--abc--", 7)));
    }
    {
        mime_boundary b("abc");
        assert(b.is_boundary(byte_view((const uint8_t*)"--abc  ", 7)));
    }
    // transfer_encoding
    assert(parse_encoding_header("base64") == transfer_encoding_type::BASE64);
    assert(parse_encoding_header("quoted-printable") == transfer_encoding_type::QUOTED_PRINTABLE);
    {
        auto v = decode_transfer_encoding(transfer_encoding_type::BASE64, (const uint8_t*)"YQ==", 4);
        assert(std::string(v.begin(), v.end()) == "a");
    }
    // base64
    {
        auto v = decode_base64((const uint8_t*)"YWJj", 4);
        assert(std::string(v.begin(), v.end()) == "abc");
    }
    {
        auto v = decode_base64((const uint8_t*)"", 0);
        assert(v.empty());
    }
    // quoted_printable
    {
        auto v = decode_quoted_printable((const uint8_t*)"Hello=20World", 13);
        assert(std::string(v.begin(), v.end()) == "Hello World");
    }
    {
        auto v = decode_quoted_printable((const uint8_t*)"a=\r\nb", 5);
        assert(std::string(v.begin(), v.end()) == "ab");
    }
    // multipart_parser
    {
        std::string body = "preamble\r\n--abc\r\nContent-Type: text/plain\r\n\r\nHello\r\n--abc--\r\n";
        auto part = parse_multipart_body("abc", byte_view((const uint8_t*)body.data(), body.size()));
        assert(part.sub_parts.size() == 1);
    }
    {
        std::string body = "--abc--";
        auto part = parse_multipart_body("abc", byte_view((const uint8_t*)body.data(), body.size()));
        assert(part.sub_parts.empty());
    }
    // message_parser
    {
        std::string raw = "From: a@b.com\r\n\r\nBody\r\n";
        auto msg = parse_message(byte_view((const uint8_t*)raw.data(), raw.size()));
        assert(msg.headers.size() == 1 && !msg.root_part.is_multipart);
    }
    {
        std::string raw = "Content-Type: multipart/mixed; boundary=abc\r\n\r\n--abc\r\n\r\ntext\r\n--abc--\r\n";
        auto msg = parse_message(byte_view((const uint8_t*)raw.data(), raw.size()));
        assert(msg.root_part.is_multipart);
    }
    // attachment_index
    {
        std::string raw = "From: a@b.com\r\n\r\nBody\r\n";
        auto msg = parse_message(byte_view((const uint8_t*)raw.data(), raw.size()));
        auto att = index_attachments(msg);
        assert(att.empty());
    }
    // url_extractor
    {
        auto urls = extract_urls("http://example.com");
        assert(urls.size() == 1 && urls[0] == "http://example.com");
    }
    {
        auto urls = extract_urls("https://example.com");
        assert(urls.size() == 1);
    }
    {
        auto urls = extract_urls("no url here");
        assert(urls.empty());
    }
    // security_policy
    {
        parsed_message msg;
        auto res = evaluate_security_policy(msg, {"exe"}, 1024);
        assert(!res.blocked);
    }
    // diagnostic_report
    {
        std::string raw = "From: a@b.com\r\n\r\nbody\r\n";
        auto msg = parse_message(byte_view((const uint8_t*)raw.data(), raw.size()));
        auto rep = create_diagnostic_report(msg);
        assert(rep.header_count == 1);
    }
    // mime_encoded_word
    {
        auto words = decode_encoded_words("=?UTF-8?Q?Hello=20World?=");
        assert(words.size() == 1 && words[0].text == "Hello World");
    }
    // mime_date_parser
    {
        auto dt = parse_date_header("Thu, 01 Jan 2025 12:00:00 +0000");
        assert(dt.has_value() && dt->day == 1);
    }
    {
        auto dt = parse_date_header("not a date");
        assert(!dt.has_value());
    }
    // message_id_parser
    {
        auto id = parse_message_id("<abc@def.com>");
        assert(id.has_value() && id->id == "abc");
    }
    {
        auto id = parse_message_id("no brackets");
        assert(!id.has_value());
    }
    // dkim_signature_parser
    {
        auto sig = parse_dkim_signature("v=1; d=example.com; s=sel; h=from:to; b=xxx");
        assert(sig.domain == "example.com" && sig.signed_headers.size() == 2);
    }
    {
        auto sig = parse_dkim_signature("");
        assert(sig.domain.empty());
    }
    // mime_type_utils
    assert(normalise_mime_type("TEXT/HTML") == "text/html");
    assert(is_multipart_type("multipart/mixed"));
    assert(!is_multipart_type("text/plain"));
    // content_disposition
    {
        auto d = parse_content_disposition("attachment; filename=x.pdf");
        assert(d.type == disposition_type::ATTACHMENT);
    }
    {
        auto d = parse_content_disposition("inline");
        assert(d.type == disposition_type::INLINE);
    }
    // rfc2231_parameter_parser
    {
        std::vector<std::pair<std::string,std::string>> raw = {{"filename*0*","utf-8''foo%20"},{"filename*1*","bar"}};
        auto combined = combine_rfc2231_params(raw);
        assert(combined.size() == 1 && combined[0].second.find("foo bar") != std::string::npos);
    }
    // received_header_parser
    {
        auto r = parse_received_header("from mx1.example.com by mx2.example.com with ESMTP id 123");
        assert(r.has_value() && r->from == "mx1.example.com" && r->by == "mx2.example.com");
    }
    // content_type_parser
    {
        auto ct = parse_content_type("text/html; charset=utf-8");
        assert(ct.media_type == "text" && ct.subtype == "html");
    }
    // smtp_conversation_parser
    {
        std::string s = "HELO example.com\r\n250 Hello\r\n";
        auto conv = parse_smtp_conversation((const uint8_t*)s.data(), s.size());
        assert(conv.lines.size() == 2 && conv.lines[0].command == smtp_command::HELO);
    }
    // email_validator
    {
        auto errs = validate_email_address("user@domain.com");
        assert(errs.empty());
    }
    {
        auto errs = validate_email_address("userdomain.com");
        assert(!errs.empty());
    }
    // html_detector
    {
        auto findings = detect_html_risks("<script>evil</script>");
        assert(!findings.empty());
    }
    {
        auto findings = detect_html_risks("<p>Hello</p>");
        assert(findings.empty());
    }
    // corpus_generator
    {
        auto files = generate_all_corpus_files();
        assert(files.size() >= 8);
    }
    // dkim_body_hasher
    {
        auto hash = dkim_hash_body("Hello\r\n", dkim_canon::SIMPLE);
        assert(hash.size() == 32);
    }
    // spf_record_parser
    {
        auto terms = parse_spf_record("v=spf1 mx -all");
        assert(terms.size() == 2);
    }
    // dmarc_record_parser
    {
        auto rec = parse_dmarc_record("v=DMARC1; p=reject");
        assert(rec.policy == "reject");
    }
    std::cout << "All auto-generated tests passed.\n";
    return 0;
}
