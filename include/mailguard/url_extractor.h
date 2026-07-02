// url_extractor.h - MailGuard MIME Core
// Extracts URLs from text content.

#ifndef MAILGUARD_URL_EXTRACTOR_H
#define MAILGUARD_URL_EXTRACTOR_H

#include <string>
#include <vector>

namespace mailguard {

std::vector<std::string> extract_urls(const std::string& text);

} // namespace mailguard

#endif // MAILGUARD_URL_EXTRACTOR_H