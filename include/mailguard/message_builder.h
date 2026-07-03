// message_builder.h – Programmatic MIME message construction
#ifndef MAILGUARD_MESSAGE_BUILDER_H
#define MAILGUARD_MESSAGE_BUILDER_H
#include <string>
#include <vector>
#include <utility>

namespace mailguard {
class message_builder {
public:
    message_builder& from(const std::string& addr);
    message_builder& to(const std::string& addr);
    message_builder& subject(const std::string& subj);
    message_builder& cc(const std::string& addr);
    message_builder& bcc(const std::string& addr);
    message_builder& add_header(const std::string& name, const std::string& value);
    message_builder& text_body(const std::string& text);
    message_builder& html_body(const std::string& html);
    message_builder& attach(const std::string& filename, const std::string& mime_type,
                            const std::string& disposition, const std::string& encoded_content,
                            const std::string& encoding = "base64");
    message_builder& multipart_mixed();
    message_builder& multipart_alternative();
    message_builder& set_boundary(const std::string& boundary);
    std::string build() const;
private:
    struct part_desc {
        std::string content_type;
        std::string content;
        std::string encoding;
        std::string disposition;
        std::string filename;
        bool is_multipart = false;
        std::string boundary;
        std::vector<part_desc> sub_parts;
    };
    std::vector<std::pair<std::string, std::string>> headers_;
    part_desc root_part_;
    std::string default_boundary_;
    void ensure_boundary();
    std::string build_part(const part_desc& part) const;
};
}
#endif
