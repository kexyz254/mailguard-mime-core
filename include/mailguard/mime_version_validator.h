// mime_version_validator.h – Validates MIME-Version headers per RFC 2045
#ifndef MAILGUARD_MIME_VERSION_VALIDATOR_H
#define MAILGUARD_MIME_VERSION_VALIDATOR_H

#include <string>

namespace mailguard {

// Parse a MIME-Version header value (e.g., "1.0") and return true if valid.
// Also populates major/minor if non‑null.
bool parse_mime_version(const std::string& header_value,
                        int* major = nullptr,
                        int* minor = nullptr);

} // namespace mailguard

#endif