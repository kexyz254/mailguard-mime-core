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
#include "mailguard/smtp_command_parser.h"
#include "mailguard/email_canonicalizer.h"
#include <cassert>
#include <iostream>
#include <string>
#include <vector>
using namespace mailguard;
int main() {
    // smtp_command_parser
    {
        auto cmd = parse_smtp_command("MAIL FROM:<a@b.com>");
        assert(cmd.type == smtp_command_type::MAIL);
        assert(cmd.mail_from.has_value() && cmd.mail_from->address == "a@b.com");
    }
    {
        auto cmd = parse_smtp_command("RCPT TO:<c@d.com>");
        assert(cmd.type == smtp_command_type::RCPT);
        assert(cmd.rcpt_to.has_value() && cmd.rcpt_to->address == "c@d.com");
    }
    {
        auto resp = parse_smtp_response("250 OK");
        assert(resp.code == 250 && resp.lines[0] == "OK");
    }
    // email_canonicalizer
    {
        assert(canonicalize_email("User@Domain.com") == "user@domain.com");
        assert(canonicalize_email("User.Name@Gmail.com") == "username@gmail.com");
        assert(canonicalize_email("user+tag@gmail.com") == "user@gmail.com");
        assert(emails_equivalent("User@Gmail.com", "u.s.e.r@gmail.com"));
    }
    // Re-test existing modules for coverage
    assert(parse_header_params("a=1; b=2").size() == 2);
    assert(!parse_address_list("invalid").empty() == false); // should be empty
    assert(extract_urls("http://x.com").size() == 1);
    assert(decode_base64((const uint8_t*)"YQ==", 4).size() == 1);
    assert(decode_quoted_printable((const uint8_t*)"=41", 3).size() == 1);
    assert(normalise_mime_type("TEXT/HTML") == "text/html");
    assert(is_multipart_type("multipart/related"));
    assert(!validate_spf_syntax("v=spf1 a")); // missing all
    assert(validate_spf_syntax("v=spf1 a -all"));
    auto dmarc = parse_dmarc_record("v=DMARC1; p=reject; rua=mailto:dmarc@x.com");
    assert(is_dmarc_valid(dmarc));
    std::cout << "All integration tests passed.\n";
    return 0;
}
