// message_builder.cc – Programmatic MIME message construction
#include "mailguard/message_builder.h"
#include <ctime>
#include <sstream>
#include <iomanip>

namespace mailguard {

message_builder& message_builder::from(const std::string& addr) {
    headers_.push_back({"From", addr}); return *this;
}
message_builder& message_builder::to(const std::string& addr) {
    headers_.push_back({"To", addr}); return *this;
}
message_builder& message_builder::subject(const std::string& subj) {
    headers_.push_back({"Subject", subj}); return *this;
}
message_builder& message_builder::cc(const std::string& addr) {
    headers_.push_back({"Cc", addr}); return *this;
}
message_builder& message_builder::bcc(const std::string& addr) {
    headers_.push_back({"Bcc", addr}); return *this;
}
message_builder& message_builder::add_header(const std::string& name, const std::string& value) {
    headers_.push_back({name, value}); return *this;
}

message_builder& message_builder::text_body(const std::string& text) {
    root_part_.content_type = "text/plain; charset=utf-8";
    root_part_.content = text;
    root_part_.encoding = "7bit";
    root_part_.is_multipart = false;
    return *this;
}

message_builder& message_builder::html_body(const std::string& html) {
    root_part_.content_type = "text/html; charset=utf-8";
    root_part_.content = html;
    root_part_.encoding = "7bit";
    root_part_.is_multipart = false;
    return *this;
}

message_builder& message_builder::attach(const std::string& filename, const std::string& mime_type,
                                         const std::string& disposition, const std::string& encoded_content,
                                         const std::string& encoding) {
    if (!root_part_.is_multipart) {
        // Convert existing simple body to a mixed multipart with the body as first part
        part_desc old = root_part_;
        root_part_ = part_desc{};
        root_part_.is_multipart = true;
        ensure_boundary();
        root_part_.sub_parts.push_back(old);
    }
    part_desc att;
    att.content_type = mime_type + "; name=\"" + filename + "\"";
    att.content = encoded_content;
    att.encoding = encoding;
    att.disposition = disposition;
    att.filename = filename;
    root_part_.sub_parts.push_back(att);
    return *this;
}

message_builder& message_builder::multipart_mixed() {
    part_desc old = root_part_;
    root_part_ = part_desc{};
    root_part_.is_multipart = true;
    root_part_.content_type = "multipart/mixed";
    ensure_boundary();
    if (!old.content.empty()) root_part_.sub_parts.push_back(old);
    return *this;
}

message_builder& message_builder::multipart_alternative() {
    part_desc old = root_part_;
    root_part_ = part_desc{};
    root_part_.is_multipart = true;
    root_part_.content_type = "multipart/alternative";
    ensure_boundary();
    if (!old.content.empty()) root_part_.sub_parts.push_back(old);
    return *this;
}

message_builder& message_builder::set_boundary(const std::string& boundary) {
    default_boundary_ = boundary;
    root_part_.boundary = boundary;
    return *this;
}

void message_builder::ensure_boundary() {
    if (default_boundary_.empty()) {
        std::ostringstream ss;
        ss << "----=_MailGuard_" << std::hex << std::time(nullptr);
        default_boundary_ = ss.str();
    }
    if (root_part_.boundary.empty()) root_part_.boundary = default_boundary_;
}

std::string message_builder::build() const {
    std::ostringstream msg;
    // Headers
    for (auto& h : headers_) {
        msg << h.first << ": " << h.second << "\r\n";
    }
    // Content-Type
    if (root_part_.is_multipart) {
        msg << "Content-Type: " << root_part_.content_type
            << "; boundary=\"" << root_part_.boundary << "\"\r\n";
    } else {
        msg << "Content-Type: " << root_part_.content_type << "\r\n";
        if (!root_part_.encoding.empty() && root_part_.encoding != "7bit") {
            msg << "Content-Transfer-Encoding: " << root_part_.encoding << "\r\n";
        }
    }
    msg << "MIME-Version: 1.0\r\n";
    // Add Date and Message-ID if not present
    bool has_date = false, has_msgid = false;
    for (auto& h : headers_) { if (h.first == "Date") has_date = true; if (h.first == "Message-ID") has_msgid = true; }
    if (!has_date) {
        time_t now = time(nullptr);
        struct tm tm;
#ifdef _WIN32
        gmtime_s(&tm, &now);
#else
        gmtime_r(&now, &tm);
#endif
        char buf[80];
        strftime(buf, sizeof(buf), "%a, %d %b %Y %H:%M:%S +0000", &tm);
        msg << "Date: " << buf << "\r\n";
    }
    if (!has_msgid) msg << "Message-ID: <" << std::hex << std::time(nullptr) << "@mailguard>\r\n";
    msg << "\r\n";

    // Body
    std::function<void(const part_desc&, std::ostringstream&)> write_part =
        [&](const part_desc& part, std::ostringstream& out) {
            if (part.is_multipart) {
                for (auto& sub : part.sub_parts) {
                    out << "--" << part.boundary << "\r\n";
                    if (!sub.is_multipart) {
                        out << "Content-Type: " << sub.content_type << "\r\n";
                        if (!sub.encoding.empty() && sub.encoding != "7bit")
                            out << "Content-Transfer-Encoding: " << sub.encoding << "\r\n";
                        if (!sub.disposition.empty()) {
                            out << "Content-Disposition: " << sub.disposition;
                            if (!sub.filename.empty()) out << "; filename=\"" << sub.filename << "\"";
                            out << "\r\n";
                        }
                        out << "\r\n" << sub.content << "\r\n";
                    } else {
                        write_part(sub, out);
                    }
                }
                out << "--" << part.boundary << "--\r\n";
            } else {
                out << part.content;
            }
        };
    write_part(root_part_, msg);
    return msg.str();
}

std::string build_part(const part_desc& part) const { return ""; } // stub

} // namespace mailguard
