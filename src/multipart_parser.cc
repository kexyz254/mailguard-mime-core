// multipart_parser.cc - MailGuard MIME Core implementation
// Fully recursive MIME multipart parser with header extraction.

#include "mailguard/multipart_parser.h"
#include "mailguard/line_reader.h"
#include "mailguard/mime_boundary.h"
#include "mailguard/rfc822_header.h"
#include "mailguard/transfer_encoding.h"
#include "mailguard/header_params.h"
#include <string>
#include <vector>
#include <memory>
#include <cstdint>

namespace mailguard {

// Forward declare for recursion
static void parse_part_body(mime_part& part, const std::string& default_boundary);

mime_part parse_multipart_body(const std::string& boundary, byte_view input) {
    mime_part root;
    root.is_multipart = true;
    root.boundary = boundary;

    mime_boundary checker(boundary);
    const uint8_t* data = input.data();
    size_t len = input.size();
    size_t pos = 0;

    // Skip preamble: scan for first boundary line
    while (pos < len) {
        // Find start of line
        size_t line_start = pos;
        while (pos < len && data[pos] != '\r' && data[pos] != '\n') ++pos;
        size_t line_len = pos - line_start;
        byte_view line(data + line_start, line_len);

        // Skip line ending
        if (pos < len && data[pos] == '\r' && pos + 1 < len && data[pos + 1] == '\n') pos += 2;
        else if (pos < len && data[pos] == '\n') pos += 1;

        if (checker.is_boundary(line)) {
            break; // found first boundary
        }
        if (checker.is_closing_boundary(line)) {
            return root; // empty multipart
        }
    }

    // Process parts
    while (pos < len) {
        // We are at the start of a part (after a boundary line)
        // Read this part's raw content until next boundary or closing boundary
        std::vector<uint8_t> part_raw;
        size_t part_start = pos;
        bool found_end = false;
        while (pos < len) {
            size_t line_start = pos;
            while (pos < len && data[pos] != '\r' && data[pos] != '\n') ++pos;
            size_t line_len = pos - line_start;
            byte_view line(data + line_start, line_len);

            size_t after_line = pos;
            if (pos < len && data[pos] == '\r' && pos + 1 < len && data[pos + 1] == '\n') after_line = pos + 2;
            else if (pos < len && data[pos] == '\n') after_line = pos + 1;

            if (checker.is_boundary(line) || checker.is_closing_boundary(line)) {
                // This part ends at line_start (not including the boundary line)
                part_raw.assign(data + part_start, data + line_start);
                bool is_closing = checker.is_closing_boundary(line);
                pos = after_line;
                found_end = true;
                if (is_closing) {
                    // No more parts
                    if (!part_raw.empty()) {
                        // Parse headers/body for this last part
                        byte_view part_view(part_raw.data(), part_raw.size());
                        auto [part_headers, part_body_view] = rfc822_header::parse_all(part_view);
                        auto part = std::make_unique<mime_part>();
                        part->headers = part_headers;
                        // Decode body
                        std::string encoding = "7bit";
                        for (auto& h : part_headers) {
                            if (h.name == "content-transfer-encoding") {
                                encoding = h.body;
                                break;
                            }
                        }
                        auto enc = parse_encoding_header(encoding);
                        part->body = decode_transfer_encoding(enc, part_body_view.data(), part_body_view.size());
                        root.sub_parts.push_back(std::move(part));
                    }
                    return root;
                }
                break;
            }
            pos = after_line;
        }
        if (!found_end) {
            // No more boundaries, rest is the last part
            part_raw.assign(data + part_start, data + len);
            if (!part_raw.empty()) {
                byte_view part_view(part_raw.data(), part_raw.size());
                auto [part_headers, part_body_view] = rfc822_header::parse_all(part_view);
                auto part = std::make_unique<mime_part>();
                part->headers = part_headers;
                std::string encoding = "7bit";
                for (auto& h : part_headers) {
                    if (h.name == "content-transfer-encoding") {
                        encoding = h.body;
                        break;
                    }
                }
                auto enc = parse_encoding_header(encoding);
                part->body = decode_transfer_encoding(enc, part_body_view.data(), part_body_view.size());
                root.sub_parts.push_back(std::move(part));
            }
            break;
        }

        if (!part_raw.empty()) {
            byte_view part_view(part_raw.data(), part_raw.size());
            auto [part_headers, part_body_view] = rfc822_header::parse_all(part_view);
            auto part = std::make_unique<mime_part>();
            part->headers = part_headers;

            // Check if this part is itself multipart
            std::string content_type;
            for (auto& h : part_headers) {
                if (h.name == "content-type") {
                    content_type = h.body;
                    break;
                }
            }
            if (content_type.find("multipart/") == 0) {
                // Extract boundary
                auto params = parse_header_params(content_type);
                std::string child_boundary;
                for (auto& p : params) {
                    if (p.first == "boundary") {
                        child_boundary = p.second;
                        break;
                    }
                }
                if (!child_boundary.empty()) {
                    // Recursively parse multipart
                    *part = parse_multipart_body(child_boundary, part_body_view);
                } else {
                    // multipart without boundary is invalid, treat as leaf
                    std::string encoding = "7bit";
                    for (auto& h : part_headers) {
                        if (h.name == "content-transfer-encoding") {
                            encoding = h.body;
                            break;
                        }
                    }
                    auto enc = parse_encoding_header(encoding);
                    part->body = decode_transfer_encoding(enc, part_body_view.data(), part_body_view.size());
                }
            } else {
                // Leaf part: decode body
                std::string encoding = "7bit";
                for (auto& h : part_headers) {
                    if (h.name == "content-transfer-encoding") {
                        encoding = h.body;
                        break;
                    }
                }
                auto enc = parse_encoding_header(encoding);
                part->body = decode_transfer_encoding(enc, part_body_view.data(), part_body_view.size());
            }
            root.sub_parts.push_back(std::move(part));
        }
    }

    return root;
}

static void parse_part_body(mime_part& part, const std::string& default_boundary) {
    // This helper can be used for additional processing if needed.
    // Currently, the parsing is fully handled in parse_multipart_body.
    (void)part;
    (void)default_boundary;
}

} // namespace mailguard