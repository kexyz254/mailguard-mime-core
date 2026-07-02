// attachment_index.cc - MailGuard MIME Core implementation
// Enhanced with RFC 2231 parameter combining.

#include "mailguard/attachment_index.h"
#include "mailguard/rfc822_header.h"
#include "mailguard/header_params.h"
#include "mailguard/content_disposition.h"
#include "mailguard/rfc2231_parameter_parser.h"
#include <string>
#include <vector>

namespace mailguard {

namespace {

void collect_attachments(const mime_part& part, std::vector<attachment_info>& attachments) {
    // Look for Content-Disposition: attachment
    for (auto& h : part.headers) {
        if (h.name == "content-disposition") {
            auto disp = parse_content_disposition(h.body);
            if (disp.type == disposition_type::ATTACHMENT) {
                attachment_info info;
                // Combine parameters with RFC 2231 support
                auto combined = combine_rfc2231_params(disp.params);
                for (auto& p : combined) {
                    if (p.first == "filename") {
                        info.filename = p.second;
                        break;
                    }
                }
                if (info.filename.empty()) {
                    // fallback: Content-Type name
                    for (auto& h2 : part.headers) {
                        if (h2.name == "content-type") {
                            auto ct_params = parse_header_params(h2.body);
                            auto combined_ct = combine_rfc2231_params(ct_params);
                            for (auto& p : combined_ct) {
                                if (p.first == "name") {
                                    info.filename = p.second;
                                    break;
                                }
                            }
                            break;
                        }
                    }
                }
                info.mime_type = "application/octet-stream";
                for (auto& h2 : part.headers) {
                    if (h2.name == "content-type") {
                        auto colon = h2.body.find(';');
                        info.mime_type = (colon != std::string::npos) ? h2.body.substr(0, colon) : h2.body;
                        break;
                    }
                }
                info.size = part.body.size();
                attachments.push_back(std::move(info));
                return;
            }
        }
    }

    // Leaf part with name param
    if (part.sub_parts.empty() && !part.body.empty()) {
        for (auto& h : part.headers) {
            if (h.name == "content-type") {
                auto ct_params = parse_header_params(h.body);
                auto combined_ct = combine_rfc2231_params(ct_params);
                for (auto& p : combined_ct) {
                    if (p.first == "name") {
                        attachment_info info;
                        info.filename = p.second;
                        auto colon = h.body.find(';');
                        info.mime_type = (colon != std::string::npos) ? h.body.substr(0, colon) : h.body;
                        info.size = part.body.size();
                        attachments.push_back(std::move(info));
                        return;
                    }
                }
            }
        }
    }

    // Recurse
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