// mime_boundary.h - MailGuard MIME Core
// Detects and matches MIME multipart boundaries.

#ifndef MAILGUARD_MIME_BOUNDARY_H
#define MAILGUARD_MIME_BOUNDARY_H

#include "mailguard/byte_view.h"
#include <string>

namespace mailguard {

class mime_boundary {
public:
    explicit mime_boundary(const std::string& boundary_string);

    // Returns true if the given line is a boundary line (i.e., "--boundary").
    bool is_boundary(byte_view line) const;

    // Returns true if the line is the closing boundary ("--boundary--").
    bool is_closing_boundary(byte_view line) const;

private:
    std::string boundary_;
    std::string delim_;      // "--boundary"
    std::string close_delim_; // "--boundary--"
};

} // namespace mailguard

#endif // MAILGUARD_MIME_BOUNDARY_H