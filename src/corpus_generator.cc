// corpus_generator.cc – Builds valid MIME messages for fuzz seeds
#include "mailguard/corpus_generator.h"
#include <sstream>
#include <string>
#include <vector>

namespace mailguard {

static std::string make_boundary() { return "----=_NextPart_001_0001"; }
static std::string make_message_id() { return "<" + std::to_string(rand()) + "@example.com>"; }

std::string generate_simple_text_message() {
    std::ostringstream s;
    s << "From: sender@example.com\r\n";
    s << "To: recipient@example.com\r\n";
    s << "Subject: Simple test message\r\n";
    s << "Date: Thu, 01 Jan 2025 12:00:00 +0000\r\n";
    s << "Message-ID: " << make_message_id() << "\r\n";
    s << "MIME-Version: 1.0\r\n";
    s << "Content-Type: text/plain; charset=us-ascii\r\n";
    s << "\r\n";
    s << "This is a simple test message.\r\n";
    s << "It has multiple lines.\r\n";
    s << "Each line ends with CRLF.\r\n";
    return s.str();
}

std::string generate_multipart_alternative() {
    std::string boundary = make_boundary();
    std::ostringstream s;
    s << "From: sender@example.com\r\n";
    s << "To: recipient@example.com\r\n";
    s << "Subject: Multipart alternative test\r\n";
    s << "Content-Type: multipart/alternative; boundary=\"" << boundary << "\"\r\n";
    s << "\r\n";
    s << "This is the preamble. It is ignored by mail clients.\r\n";
    s << "--" << boundary << "\r\n";
    s << "Content-Type: text/plain; charset=utf-8\r\n";
    s << "\r\n";
    s << "Plain text version of the message.\r\n";
    s << "It contains UTF-8: Café résumé.\r\n";
    s << "--" << boundary << "\r\n";
    s << "Content-Type: text/html; charset=utf-8\r\n";
    s << "\r\n";
    s << "<html><body><p>HTML version of the message.</p></body></html>\r\n";
    s << "--" << boundary << "--\r\n";
    return s.str();
}

std::string generate_multipart_mixed_with_attachment() {
    std::string boundary = "----=_Part_002";
    std::ostringstream s;
    s << "From: alice@example.com\r\n";
    s << "To: bob@example.com\r\n";
    s << "Subject: File attached\r\n";
    s << "Content-Type: multipart/mixed; boundary=\"" << boundary << "\"\r\n";
    s << "\r\n";
    s << "--" << boundary << "\r\n";
    s << "Content-Type: text/plain\r\n";
    s << "\r\n";
    s << "Please see the attached file.\r\n";
    s << "--" << boundary << "\r\n";
    s << "Content-Type: application/octet-stream; name=test.bin\r\n";
    s << "Content-Transfer-Encoding: base64\r\n";
    s << "Content-Disposition: attachment; filename=test.bin\r\n";
    s << "\r\n";
    s << "AAECAwQFBgcICQoLDA0ODxAREhMUFRYXGBkaGxwdHh8=\r\n";
    s << "--" << boundary << "--\r\n";
    return s.str();
}

std::string generate_message_with_encoded_subject() {
    std::ostringstream s;
    s << "From: =?UTF-8?Q?J=C3=BCrgen?= <j@example.com>\r\n";
    s << "To: recipient@example.com\r\n";
    s << "Subject: =?ISO-8859-1?Q?Test=20with=20=FC?=\r\n";
    s << "\r\n";
    s << "Body text.\r\n";
    return s.str();
}

std::string generate_message_with_long_header() {
    std::ostringstream s;
    s << "Received: from mx1.example.com (mx1.example.com [192.168.1.1])\r\n";
    s << " by mx2.example.com (Postfix) with ESMTP id 1A2B3C4D5E\r\n";
    s << " for <recipient@example.com>; Thu, 1 Jan 2025 12:00:00 +0000 (UTC)\r\n";
    s << "Received: from localhost (localhost [127.0.0.1])\r\n";
    s << " by mx1.example.com (Postfix) with ESMTP id F6E5D4C3B2A\r\n";
    s << " for <recipient@example.com>; Thu, 1 Jan 2025 11:59:59 +0000 (UTC)\r\n";
    s << "From: sender@example.com\r\n";
    s << "To: recipient@example.com\r\n";
    s << "Subject: Long headers test\r\n";
    s << "\r\n";
    s << "Body.\r\n";
    return s.str();
}

std::string generate_message_with_many_recipients(int count) {
    std::ostringstream s;
    s << "From: sender@example.com\r\n";
    for (int i = 0; i < count; ++i) {
        s << "To: user" << i << "@example.com\r\n";
    }
    s << "Subject: Many recipients\r\n";
    s << "\r\n";
    s << "Body.\r\n";
    return s.str();
}

std::string generate_message_with_nested_multipart() {
    std::string outer = "----=_Outer";
    std::string inner = "----=_Inner";
    std::ostringstream s;
    s << "Content-Type: multipart/mixed; boundary=\"" << outer << "\"\r\n";
    s << "\r\n";
    s << "--" << outer << "\r\n";
    s << "Content-Type: multipart/alternative; boundary=\"" << inner << "\"\r\n";
    s << "\r\n";
    s << "--" << inner << "\r\n";
    s << "Content-Type: text/plain\r\n\r\nPlain text.\r\n";
    s << "--" << inner << "\r\n";
    s << "Content-Type: text/html\r\n\r\n<html>HTML</html>\r\n";
    s << "--" << inner << "--\r\n";
    s << "--" << outer << "\r\n";
    s << "Content-Type: application/pdf; name=doc.pdf\r\n";
    s << "Content-Transfer-Encoding: base64\r\n\r\nJVBERi0xLjQK\r\n";
    s << "--" << outer << "--\r\n";
    return s.str();
}

std::string generate_message_with_invalid_boundary() {
    // Missing closing boundary – useful for fuzzing robustness
    std::ostringstream s;
    s << "Content-Type: multipart/mixed; boundary=abc\r\n\r\n";
    s << "--abc\r\nContent-Type: text/plain\r\n\r\nHello\r\n";
    s << "--abc\r\nContent-Type: text/html\r\n\r\n<html>\r\n";
    // intentionally missing closing boundary
    return s.str();
}

std::string generate_message_with_missing_colon() {
    std::ostringstream s;
    s << "From sender@example.com\r\n"; // missing colon
    s << "To: recipient@example.com\r\n";
    s << "Subject: Missing colon test\r\n\r\nBody.\r\n";
    return s.str();
}

std::vector<std::string> generate_all_corpus_files() {
    std::vector<std::string> corpus;
    corpus.push_back(generate_simple_text_message());
    corpus.push_back(generate_multipart_alternative());
    corpus.push_back(generate_multipart_mixed_with_attachment());
    corpus.push_back(generate_message_with_encoded_subject());
    corpus.push_back(generate_message_with_long_header());
    corpus.push_back(generate_message_with_many_recipients(5));
    corpus.push_back(generate_message_with_nested_multipart());
    corpus.push_back(generate_message_with_invalid_boundary());
    corpus.push_back(generate_message_with_missing_colon());
    return corpus;
}

} // namespace mailguard