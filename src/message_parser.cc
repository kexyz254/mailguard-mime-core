// message_parser.cc - MailGuard MIME Core implementation
// Full message parsing: headers + MIME body, with encoding and nesting.

#include "mailguard/message_parser.h"
#include "mailguard/rfc822_header.h"
#include "mailguard/transfer_encoding.h"
#include "mailguard/header_params.h"
#include <string>
#include <vector>
#include <cstdint>

namespace mailguard {

parsed_message parse_message(byte_view input) {
    parsed_message msg;

    // Parse all headers, getting the body as the remainder
    auto [headers, body_view] = rfc822_header::parse_all(input);
    msg.headers = std::move(headers);

    // Determine top-level Content-Type
    std::string content_type;
    std::string encoding = "7bit";
    for (auto& h : msg.headers) {
        if (h.name == "content-type") content_type = h.body;
        if (h.name == "content-transfer-encoding") encoding = h.body;
    }

    // Check if multipart
    if (content_type.find("multipart/") == 0) {
        auto params = parse_header_params(content_type);
        std::string boundary;
        for (auto& p : params) {
            if (p.first == "boundary") {
                boundary = p.second;
                break;
            }
        }
        if (!boundary.empty()) {
            msg.root_part = parse_multipart_body(boundary, body_view);
        } else {
            // Invalid multipart, treat body as raw
            auto enc = parse_encoding_header(encoding);
            msg.root_part.body = decode_transfer_encoding(enc, body_view.data(), body_view.size());
        }
    } else {
        // Single part: decode body
        auto enc = parse_encoding_header(encoding);
        msg.root_part.body = decode_transfer_encoding(enc, body_view.data(), body_view.size());
    }

    return msg;
}

} // namespace mailguard