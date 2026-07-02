// dkim_signature_parser.h - MailGuard MIME Core
// Parses DKIM-Signature headers (RFC 6376).

#ifndef MAILGUARD_DKIM_SIGNATURE_PARSER_H
#define MAILGUARD_DKIM_SIGNATURE_PARSER_H

#include <string>
#include <vector>
#include <utility>

namespace mailguard {

struct dkim_signature {
    std::string algorithm;       // a=
    std::string signature;       // b= (base64)
    std::string body_hash;       // bh=
    std::string canonicalization;// c=
    std::string domain;          // d=
    std::string selector;        // s=
    std::string identity;        // i= (optional)
    std::vector<std::string> signed_headers; // h= (colon-separated list)
};

dkim_signature parse_dkim_signature(const std::string& header_value);

} // namespace mailguard

#endif // MAILGUARD_DKIM_SIGNATURE_PARSER_H