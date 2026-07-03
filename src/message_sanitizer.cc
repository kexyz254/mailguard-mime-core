// message_sanitizer.cc – Rebuilds a safe copy of a parsed message
#include "mailguard/message_sanitizer.h"
#include "mailguard/attachment_index.h"
#include "mailguard/url_extractor.h"
#include "mailguard/html_detector.h"
#include "mailguard/html_sanitizer.h"
#include "mailguard/mime_type_utils.h"
#include "mailguard/magic_byte_detector.h"
#include "mailguard/charset_converter.h"
#include <algorithm>
#include <sstream>
#include <iomanip>

namespace mailguard {

namespace {

// Quote a string for safe insertion into headers
std::string quote_header_value(const std::string& v) {
    if (v.find('"') != std::string::npos || v.find(' ') != std::string::npos)
        return "\"" + v + "\"";
    return v;
}

// Generate a safe boundary string
std::string make_boundary() {
    static int counter = 0;
    std::ostringstream ss;
    ss << "----=_MailGuard_NextPart_" << std::hex << (++counter);
    return ss.str();
}

// Check if attachment should be removed
bool should_remove_attachment(const attachment_info& att, const sanitizer_config& cfg) {
    // Check size
    if (att.size > cfg.max_attachment_size) return true;
    // Check extension
    std::string ext;
    size_t dot = att.filename.find_last_of('.');
    if (dot != std::string::npos) {
        ext = att.filename.substr(dot + 1);
        std::transform(ext.begin(), ext.end(), ext.begin(), ::tolower);
        if (cfg.blocked_extensions.count(ext)) return true;
    }
    // Check MIME type
    std::string norm_mime = normalise_mime_type(att.mime_type);
    if (cfg.dangerous_mime_types.count(norm_mime)) return true;

    // Check magic bytes against claimed MIME type
    if (!att.body.empty()) {
        std::string magic = detect_mime_by_magic(att.body.data(), att.body.size());
        if (magic != "application/octet-stream" && magic != norm_mime) {
            // Mismatch: dangerous
            return true;
        }
    }
    return false;
}

// Recursively sanitize a mime_part and return a rebuilt string
std::string sanitize_part(const mime_part& part, const sanitizer_config& cfg,
                          std::vector<std::string>& removed) {
    std::ostringstream out;

    if (part.is_multipart) {
        std::string boundary = part.boundary.empty() ? make_boundary() : part.boundary;
        out << "Content-Type: multipart/mixed; boundary=\"" << boundary << "\"\r\n\r\n";
        out << "This is a sanitized message.\r\n";
        for (const auto& sub : part.sub_parts) {
            out << "--" << boundary << "\r\n";
            if (sub->is_multipart) {
                out << sanitize_part(*sub, cfg, removed);
            } else {
                // Check if this leaf part should be removed
                bool remove = false;
                std::string reason;
                // Check Content-Type
                for (const auto& h : sub->headers) {
                    if (h.name == "content-type") {
                        std::string norm = normalise_mime_type(h.body);
                        if (cfg.dangerous_mime_types.count(norm)) {
                            remove = true;
                            reason = "Dangerous MIME type: " + h.body;
                        }
                        break;
                    }
                }
                // Check Content-Disposition
                for (const auto& h : sub->headers) {
                    if (h.name == "content-disposition" && h.body.find("attachment") != std::string::npos) {
                        // Check filename extension
                        size_t fn = h.body.find("filename=");
                        if (fn != std::string::npos) {
                            std::string filename = h.body.substr(fn + 10);
                            if (!filename.empty() && filename.front() == '"') {
                                size_t endq = filename.find('"', 1);
                                if (endq != std::string::npos) filename = filename.substr(1, endq-1);
                            }
                            std::string ext;
                            size_t dot = filename.find_last_of('.');
                            if (dot != std::string::npos) {
                                ext = filename.substr(dot + 1);
                                std::transform(ext.begin(), ext.end(), ext.begin(), ::tolower);
                                if (cfg.blocked_extensions.count(ext)) {
                                    remove = true;
                                    reason = "Blocked extension: " + ext;
                                }
                            }
                        }
                        break;
                    }
                }
                if (!remove) {
                    // Write headers
                    for (const auto& h : sub->headers) {
                        out << h.name << ": " << h.body << "\r\n";
                    }
                    out << "\r\n";
                    // Write body (possibly sanitize HTML)
                    std::string body_str(reinterpret_cast<const char*>(sub->body.data()), sub->body.size());
                    if (cfg.strip_active_content) {
                        // Check if content-type is text/html
                        bool is_html = false;
                        for (const auto& h : sub->headers) {
                            if (h.name == "content-type" && normalise_mime_type(h.body) == "text/html") {
                                is_html = true; break;
                            }
                        }
                        if (is_html) {
                            std::string clean = sanitize_html(body_str);
                            out << clean << "\r\n";
                        } else {
                            out << body_str << "\r\n";
                        }
                    } else {
                        out << body_str << "\r\n";
                    }
                } else {
                    removed.push_back("Removed part: " + reason);
                    // Replace with a placeholder text part
                    out << "Content-Type: text/plain\r\n\r\n";
                    out << "[Removed by MailGuard: " << reason << "]\r\n";
                }
            }
        }
        out << "--" << boundary << "--\r\n";
    } else {
        // Single leaf part
        bool remove = false;
        std::string reason;
        for (const auto& h : part.headers) {
            if (h.name == "content-type" && cfg.dangerous_mime_types.count(normalise_mime_type(h.body))) {
                remove = true;
                reason = "Dangerous MIME type: " + h.body;
                break;
            }
        }
        if (!remove) {
            for (const auto& h : part.headers) out << h.name << ": " << h.body << "\r\n";
            out << "\r\n";
            std::string body_str(reinterpret_cast<const char*>(part.body.data()), part.body.size());
            if (cfg.strip_active_content) {
                bool is_html = false;
                for (const auto& h : part.headers) {
                    if (h.name == "content-type" && normalise_mime_type(h.body) == "text/html") {
                        is_html = true; break;
                    }
                }
                out << (is_html ? sanitize_html(body_str) : body_str) << "\r\n";
            } else {
                out << body_str << "\r\n";
            }
        } else {
            removed.push_back("Removed part: " + reason);
            out << "Content-Type: text/plain\r\n\r\n[Removed by MailGuard: " << reason << "]\r\n";
        }
    }
    return out.str();
}

} // anonymous namespace

sanitize_result sanitize_message(const std::string& raw_message,
                                 const sanitizer_config& config) {
    sanitize_result result;
    result.modified = false;

    // Parse the raw message
    byte_view input(reinterpret_cast<const uint8_t*>(raw_message.data()), raw_message.size());
    parsed_message msg = parse_message(input);

    // Rebuild headers (with safe values)
    std::ostringstream out;
    for (const auto& h : msg.headers) {
        // Skip potentially dangerous headers
        if (h.name == "bcc" || h.name == "return-receipt-to" || h.name == "disposition-notification-to") {
            result.removed_items.push_back("Removed header: " + h.name);
            result.modified = true;
            continue;
        }
        out << h.name << ": " << h.body << "\r\n";
    }

    // Sanitize body
    std::string sanitized_body = sanitize_part(msg.root_part, config, result.removed_items);
    out << sanitized_body;

    result.safe_message = out.str();
    if (!result.removed_items.empty()) result.modified = true;
    return result;
}

} // namespace mailguard