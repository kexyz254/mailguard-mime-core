// attachment_index.cc - Enhanced attachment indexer.
// attachment_index.cc - MailGuard MIME Core implementation
#include "mailguard/attachment_index.h"
#include "mailguard/rfc822_header.h"
#include "mailguard/header_params.h"
#include "mailguard/content_disposition.h"
#include "mailguard/rfc2231_parameter_parser.h"
#include "mailguard/mime_type_utils.h"   // <-- add this
#include <string>
#include <vector>

namespace mailguard {

namespace {

void collect(const mime_part& part, std::vector<attachment_info>& out) {
    for (auto& h : part.headers) {
        if (h.name == "content-disposition") {
            auto disp = parse_content_disposition(h.body);
            if (disp.type == disposition_type::ATTACHMENT) {
                attachment_info info;
                auto combined = combine_rfc2231_params(disp.params);
                for (auto& p : combined) {
                    if (p.first == "filename") { info.filename = p.second; break; }
                }
                if (info.filename.empty()) {
                    for (auto& h2 : part.headers) {
                        if (h2.name == "content-type") {
                            auto ct = parse_header_params(h2.body);
                            auto comb = combine_rfc2231_params(ct);
                            for (auto& p : comb) if (p.first == "name") { info.filename = p.second; break; }
                            break;
                        }
                    }
                }
                info.mime_type = "application/octet-stream";
                for (auto& h2 : part.headers) {
                    if (h2.name == "content-type") {
                        info.mime_type = normalise_mime_type(h2.body);
                        break;
                    }
                }
                info.size = part.body.size();
                out.push_back(std::move(info));
                return;
            }
        }
    }
    // leaf part with name
    if (part.sub_parts.empty() && !part.body.empty()) {
        for (auto& h : part.headers) {
            if (h.name == "content-type") {
                auto ct = parse_header_params(h.body);
                auto comb = combine_rfc2231_params(ct);
                for (auto& p : comb) if (p.first == "name") {
                    attachment_info info;
                    info.filename = p.second;
                    info.mime_type = normalise_mime_type(h.body);
                    info.size = part.body.size();
                    out.push_back(std::move(info));
                    return;
                }
            }
        }
    }
    for (auto& sub : part.sub_parts) collect(*sub, out);
}

} // anonymous namespace

std::vector<attachment_info> index_attachments(const parsed_message& msg) {
    std::vector<attachment_info> result;
    collect(msg.root_part, result);
    return result;
}

} // namespace mailguard