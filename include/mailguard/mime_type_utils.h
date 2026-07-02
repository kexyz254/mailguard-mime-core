// mime_type_utils.h - MailGuard MIME Core
// Normalises MIME type strings for comparison and policy evaluation.

#ifndef MAILGUARD_MIME_TYPE_UTILS_H
#define MAILGUARD_MIME_TYPE_UTILS_H

#include <string>

namespace mailguard {

// Return the lowercased, parameter-stripped MIME type (e.g., "text/html").
std::string normalise_mime_type(const std::string& content_type);

// Return true if the given Content-Type value indicates a multipart message.
bool is_multipart_type(const std::string& content_type);

} // namespace mailguard

#endif // MAILGUARD_MIME_TYPE_UTILS_H