// rfc2231_parameter_parser.h - MailGuard MIME Core
// Parses RFC 2231 parameter value continuations (e.g., filename*0*=utf-8''...).

#ifndef MAILGUARD_RFC2231_PARAMETER_PARSER_H
#define MAILGUARD_RFC2231_PARAMETER_PARSER_H

#include <string>
#include <vector>
#include <utility>

namespace mailguard {

// Given a list of raw key-value parameters from header_params or content_disposition,
// combine RFC 2231 continuations (key*N, key*N*, key*0*=charset'lang'value) into
// a single value per attribute.
std::vector<std::pair<std::string, std::string>> combine_rfc2231_params(
    const std::vector<std::pair<std::string, std::string>>& raw_params);

} // namespace mailguard

#endif // MAILGUARD_RFC2231_PARAMETER_PARSER_H