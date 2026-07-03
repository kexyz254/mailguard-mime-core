// rfc822_header.h - MailGuard MIME Core
// Parses RFC 5322 headers from a raw block.

#ifndef MAILGUARD_RFC822_HEADER_H
#define MAILGUARD_RFC822_HEADER_H

#include "mailguard/byte_view.h"
#include <optional>
#include <string>
#include <vector>
#include <utility>

namespace mailguard {

struct rfc822_header {
    std::string name;   // lowercased
    std::string body;   // unfolded value

    // Parse a single header from a contiguous block.
    // Returns the parsed header and the remaining unparsed input.
    static std::optional<std::pair<rfc822_header, byte_view>> parse_one(byte_view input);

    // Parse all headers from the input until an empty line or end of input.
    // Returns the list of headers and the remaining body (after the empty line).
    static std::pair<std::vector<rfc822_header>, byte_view> parse_all(byte_view input);
};

} // namespace mailguard

#endif // MAILGUARD_RFC822_HEADER_H