// message_sanitizer.h – Rebuilds a safe copy of a parsed message
#ifndef MAILGUARD_MESSAGE_SANITIZER_H
#define MAILGUARD_MESSAGE_SANITIZER_H

#include "mailguard/message_parser.h"
#include <string>
#include <vector>
#include <set>

namespace mailguard {

struct sanitizer_config {
    std::set<std::string> blocked_extensions = {"exe","scr","dll","bat","cmd","msi","vbs","ps1"};
    std::set<std::string> dangerous_mime_types = {
        "application/x-msdownload","application/x-msdos-program",
        "application/x-shockwave-flash","text/javascript",
        "application/x-java-applet","application/x-java-jnlp-file"
    };
    bool strip_active_content = true;
    bool rewrite_urls = false;
    size_t max_attachment_size = 10 * 1024 * 1024; // 10 MB
};

struct sanitize_result {
    std::string safe_message;        // the rebuilt RFC 5322 message
    std::vector<std::string> removed_items; // what was taken out
    bool modified;
};

// Takes a raw message, parses it, and produces a safe version.
sanitize_result sanitize_message(const std::string& raw_message,
                                 const sanitizer_config& config = {});

} // namespace mailguard

#endif // MAILGUARD_MESSAGE_SANITIZER_H