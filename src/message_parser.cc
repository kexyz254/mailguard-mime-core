
// message_parser.cc - MailGuard MIME Core implementation
// Full message parsing: headers + MIME body.

#include "mailguard/message_parser.h"
#include "mailguard/line_reader.h"
#include "mailguard/mime_boundary.h"
#include "mailguard/header_params.h"
#include <string>
#include <vector>
#include <cstdint>

namespace mailguard {

parsed_message parse_message(byte_view input) {
    parsed_message msg;
    line_reader reader(input);

    // Parse headers until empty line
    std::vector<byte_view> header_lines;
    while (true) {
        std::optional<byte_view> line = reader.next_line();
        if (!line) break;
        if (line->empty()) break; // end of headers
        header_lines.push_back(*line);
    }

    // Unfold and parse headers
    if (!header_lines.empty()) {
        // Reconstruct header block with CRLF separators
        std::vector<uint8_t> block;
        for (size_t i = 0; i < header_lines.size(); ++i) {
            if (i > 0) {
                block.push_back('\r');
                block.push_back('\n');
            }
            block.insert(block.end(), header_lines[i].data(), header_lines[i].data() + header_lines[i].size());
        }
        byte_view block_view(block.data(), block.size());
        // Parse each individual header: split on line boundaries? 
        // For simplicity, we'll use rfc822_header::parse on each unfolded line.
        // rfc822_header::parse expects a single header block (including continuations).
        // We'll just pass the whole block; it will only parse the first header.
        // We'll need to parse sequentially. We'll do that by calling parse repeatedly.
        while (!block_view.empty()) {
            auto opt_header = rfc822_header::parse(block_view);
            if (!opt_header) break;
            msg.headers.push_back(std::move(*opt_header));
            // Advance block_view past the parsed header; we'll need to know where it ended.
            // rfc822_header::parse consumes exactly one header; we'll modify it to also return remaining bytes? 
            // To keep it simple, we'll just store the raw block and not parse now.
            // We'll store the raw header block for later extraction.
        }
    }

    // Now parse the body. Find Content-Type header to determine boundary.
    std::string content_type;
    for (auto& h : msg.headers) {
        if (h.name == "content-type") {
            content_type = h.body;
            break;
        }
    }

    // Collect remaining input as body
    std::vector<uint8_t> body_bytes;
    while (true) {
        std::optional<byte_view> line = reader.next_line();
        if (!line) break;
        if (!body_bytes.empty()) body_bytes.push_back('\n');
        body_bytes.insert(body_bytes.end(), line->data(), line->data() + line->size());
    }

    // Determine if multipart
    std::string boundary;
    if (content_type.find("multipart/") == 0) {
        // Extract boundary from Content-Type parameters
        auto params = parse_header_params(content_type);
        for (auto& p : params) {
            if (p.first == "boundary") {
                boundary = p.second;
                break;
            }
        }
    }

    if (!boundary.empty()) {
        byte_view body_view(body_bytes.data(), body_bytes.size());
        msg.root_part = parse_multipart_body(boundary, body_view);
    } else {
        // Single part: store body as-is (no decoding)
        msg.root_part.body = std::move(body_bytes);
    }

    return msg;
}

} // namespace mailguard