// attachment_index.cc - MailGuard MIME Core implementation

#include "mailguard/attachment_index.h"
#include "mailguard/rfc822_header.h"
#include "mailguard/header_params.h"
#include <string>
#include <vector>

namespace mailguard {

namespace {

void collect_attachments(const mime_part& part, std::vector<attachment_info>& attachments) {
    // Check for Content-Disposition: attachment
    for (auto& h : part.headers) {
        if (h.name == "content-disposition" && h.body.find("attachment") != std::string::npos) {
            attachment_info info;
            // Extract filename from Content-Disposition or Content-Type name
            auto params = parse_header_params(h.body);
            for (auto& p : params) {
                if (p.first == "filename") {
                    info.filename = p.second;
                    break;
                }
            }
            if (info.filename.empty()) {
                // fallback: try Content-Type name
                for (auto& h2 : part.headers) {
                    if (h2.name == "content-type") {
                        auto params2 = parse_header_params(h2.body);
                        for (auto& p2 : params2) {
                            if (p2.first == "name") {
                                info.filename = p2.second;
                                break;
                            }
                        }
                        break;
                    }
                }
            }
            info.mime_type = "application/octet-stream"; // default
            for (auto& h2 : part.headers) {
                if (h2.name == "content-type") {
                    info.mime_type = h2.body.substr(0, h2.body.find(';')); // trim params
                    break;
                }
            }
            info.size = part.body.size();
            attachments.push_back(std::move(info));
            return; // only one disposition per part
        }
    }

    // If not explicitly attachment but is a leaf part with a filename param, include it
    if (part.sub_parts.empty() && !part.body.empty()) {
        for (auto& h : part.headers) {
            if (h.name == "content-type") {
                auto params = parse_header_params(h.body);
                for (auto& p : params) {
                    if (p.first == "name") {
                        attachment_info info;
                        info.filename = p.second;
                        info.mime_type = h.body.substr(0, h.body.find(';'));
                        info.size = part.body.size();
                        attachments.push_back(std::move(info));
                        return;
                    }
                }
            }
        }
    }

    // Recurse into sub-parts
    for (auto& sub : part.sub_parts) {
        collect_attachments(*sub, attachments);
    }
}

} // anonymous namespace

std::vector<attachment_info> index_attachments(const parsed_message& msg) {
    std::vector<attachment_info> result;
    collect_attachments(msg.root_part, result);
    return result;
}

} // namespace mailguard