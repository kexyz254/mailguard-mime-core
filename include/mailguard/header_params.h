// header_params.h - MailGuard MIME Core
// Parses MIME parameter lists (Content-Type, Content-Disposition).

#ifndef MAILGUARD_HEADER_PARAMS_H
#define MAILGUARD_HEADER_PARAMS_H

#include <string>
#include <vector>
#include <utility>

namespace mailguard {

// A single parameter: key (lowercase), value (unquoted if necessary).
using param_t = std::pair<std::string, std::string>;

std::vector<param_t> parse_header_params(const std::string& body);

} // namespace mailguard

#endif // MAILGUARD_HEADER_PARAMS_H