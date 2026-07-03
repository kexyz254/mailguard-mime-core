// mime_part_builder.h – Fluent builder for MIME parts and messages
#ifndef MAILGUARD_MIME_PART_BUILDER_H
#define MAILGUARD_MIME_PART_BUILDER_H

#include <string>
#include <vector>
#include <memory>
#include <cstdint>

namespace mailguard {

class mime_part_builder {
public:
    mime_part_builder();

    // Content-Type and body
    mime_part_builder& set_content_type(const std::string& type);
    mime_part_builder& set_body(const std::string& data);
    mime_part_builder& set_body(const std::vector<uint8_t>& data);
    mime_part_builder& set_transfer_encoding(const std::string& enc);

    // Headers
    mime_part_builder& add_header(const std::string& name, const std::string& value);
    mime_part_builder& set_content_disposition(const std::string& disp);
    mime_part_builder& set_filename(const std::string& filename);

    // Multipart
    mime_part_builder& make_multipart(const std::string& subtype = "mixed");
    mime_part_builder& add_child(mime_part_builder child);

    // Build the final MIME part as a byte vector (headers + body)
    std::vector<uint8_t> build() const;

    // Build a complete RFC 5322 message (with From, To, Subject, etc.)
    std::vector<uint8_t> build_message(const std::string& from,
                                       const std::string& to,
                                       const std::string& subject) const;

private:
    struct part_impl;
    std::shared_ptr<part_impl> impl_;
    void ensure_impl();
};

} // namespace mailguard

#endif // MAILGUARD_MIME_PART_BUILDER_H