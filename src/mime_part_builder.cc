// mime_part_builder.cc – Fluent builder for MIME parts
#include "mailguard/mime_part_builder.h"
#include <sstream>
#include <stdexcept>
#include <algorithm>
#include <ctime>
#include <iomanip>

namespace mailguard {

struct mime_part_builder::part_impl {
    std::string content_type;
    std::vector<uint8_t> body;
    std::string transfer_encoding;
    std::vector<std::pair<std::string, std::string>> headers;
    bool is_multipart = false;
    std::string multipart_subtype;
    std::string boundary;
    std::vector<mime_part_builder> children;
};

mime_part_builder::mime_part_builder() : impl_(std::make_shared<part_impl>()) {}

void mime_part_builder::ensure_impl() {
    if (!impl_) impl_ = std::make_shared<part_impl>();
}

mime_part_builder& mime_part_builder::set_content_type(const std::string& type) {
    ensure_impl();
    impl_->content_type = type;
    return *this;
}

mime_part_builder& mime_part_builder::set_body(const std::string& data) {
    ensure_impl();
    impl_->body.assign(data.begin(), data.end());
    return *this;
}

mime_part_builder& mime_part_builder::set_body(const std::vector<uint8_t>& data) {
    ensure_impl();
    impl_->body = data;
    return *this;
}

mime_part_builder& mime_part_builder::set_transfer_encoding(const std::string& enc) {
    ensure_impl();
    impl_->transfer_encoding = enc;
    return *this;
}

mime_part_builder& mime_part_builder::add_header(const std::string& name, const std::string& value) {
    ensure_impl();
    impl_->headers.emplace_back(name, value);
    return *this;
}

mime_part_builder& mime_part_builder::set_content_disposition(const std::string& disp) {
    return add_header("Content-Disposition", disp);
}

mime_part_builder& mime_part_builder::set_filename(const std::string& filename) {
    ensure_impl();
    // Add filename parameter to Content-Disposition
    for (auto& h : impl_->headers) {
        if (h.first == "Content-Disposition") {
            h.second += "; filename=\"" + filename + "\"";
            return *this;
        }
    }
    // If no disposition set, create one
    add_header("Content-Disposition", "attachment; filename=\"" + filename + "\"");
    return *this;
}

mime_part_builder& mime_part_builder::make_multipart(const std::string& subtype) {
    ensure_impl();
    impl_->is_multipart = true;
    impl_->multipart_subtype = subtype;
    // Generate a boundary
    static int counter = 0;
    std::ostringstream ss;
    ss << "----=_Part_" << std::hex << (++counter) << "_" << std::time(nullptr);
    impl_->boundary = ss.str();
    impl_->content_type = "multipart/" + subtype + "; boundary=\"" + impl_->boundary + "\"";
    return *this;
}

mime_part_builder& mime_part_builder::add_child(mime_part_builder child) {
    ensure_impl();
    if (!impl_->is_multipart) {
        // Convert to multipart if adding children
        mime_part_builder old = *this;
        make_multipart("mixed");
        impl_->children.push_back(old);
    }
    impl_->children.push_back(std::move(child));
    return *this;
}

std::vector<uint8_t> mime_part_builder::build() const {
    if (!impl_) return {};
    std::ostringstream out;

    // Write headers
    out << "Content-Type: " << impl_->content_type << "\r\n";
    if (!impl_->transfer_encoding.empty()) {
        out << "Content-Transfer-Encoding: " << impl_->transfer_encoding << "\r\n";
    }
    for (const auto& h : impl_->headers) {
        out << h.first << ": " << h.second << "\r\n";
    }
    out << "MIME-Version: 1.0\r\n";
    out << "\r\n";

    if (impl_->is_multipart) {
        for (const auto& child : impl_->children) {
            out << "--" << impl_->boundary << "\r\n";
            std::vector<uint8_t> child_bytes = child.build();
            // Strip the outer headers from child and extract just the body part
            // For simplicity, we just append the child's raw output (which includes its headers)
            out.write(reinterpret_cast<const char*>(child_bytes.data()), child_bytes.size());
        }
        out << "--" << impl_->boundary << "--\r\n";
    } else {
        out.write(reinterpret_cast<const char*>(impl_->body.data()), impl_->body.size());
        if (!impl_->body.empty() && impl_->body.back() != '\n') out << "\r\n";
    }

    std::string result = out.str();
    return std::vector<uint8_t>(result.begin(), result.end());
}

std::vector<uint8_t> mime_part_builder::build_message(const std::string& from,
                                                      const std::string& to,
                                                      const std::string& subject) const {
    std::ostringstream msg;
    // Standard message headers
    msg << "From: " << from << "\r\n";
    msg << "To: " << to << "\r\n";
    msg << "Subject: " << subject << "\r\n";

    // Date header
    std::time_t now = std::time(nullptr);
    struct tm tm;
#ifdef _WIN32
    gmtime_s(&tm, &now);
#else
    gmtime_r(&now, &tm);
#endif
    char date_buf[80];
    std::strftime(date_buf, sizeof(date_buf), "%a, %d %b %Y %H:%M:%S +0000", &tm);
    msg << "Date: " << date_buf << "\r\n";

    // Message-ID
    msg << "Message-ID: <" << std::hex << now << "@mailguard>\r\n";

    // Build the body part and append
    std::vector<uint8_t> body = build();
    msg.write(reinterpret_cast<const char*>(body.data()), body.size());

    std::string result = msg.str();
    return std::vector<uint8_t>(result.begin(), result.end());
}

} // namespace mailguard