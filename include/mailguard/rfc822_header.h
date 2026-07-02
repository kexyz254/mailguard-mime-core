// rfc822_header.h - MailGuard MIME Core
// Parses a single RFC 5322 header block (name: body) with unfolding.

#ifndef MAILGUARD_RFC822_HEADER_H
#define MAILGUARD_RFC822_HEADER_H

#include "mailguard/byte_view.h"
#include <optional>
#include <string>
#include <vector>

namespace mailguard {

struct rfc822_header {
    std::string name;   // lowercased
    std::string body;   // unfolded value

    // Parse from a contiguous header block (multiple lines).
    // Returns std::nullopt if the header is syntactically invalid.
    static std::optional<rfc822_header> parse(byte_view input);
};

} // namespace mailguard

#endif // MAILGUARD_RFC822_HEADER_H