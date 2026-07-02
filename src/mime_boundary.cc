// mime_boundary.cc - MailGuard MIME Core implementation

#include "mailguard/mime_boundary.h"
#include <string>

namespace mailguard {

mime_boundary::mime_boundary(const std::string& boundary_string)
    : boundary_(boundary_string),
      delim_("--" + boundary_string),
      close_delim_("--" + boundary_string + "--") {}

bool mime_boundary::is_boundary(byte_view line) const {
    if (line.size() < delim_.size()) return false;
    for (size_t i = 0; i < delim_.size(); ++i) {
        if (line[i] != static_cast<uint8_t>(delim_[i])) return false;
    }
    // Line must be exactly the delimiter (maybe followed by whitespace, which we ignore).
    // We'll accept if the rest of the line is only whitespace.
    for (size_t i = delim_.size(); i < line.size(); ++i) {
        if (line[i] != ' ' && line[i] != '\t') return false;
    }
    return true;
}

bool mime_boundary::is_closing_boundary(byte_view line) const {
    if (line.size() < close_delim_.size()) return false;
    for (size_t i = 0; i < close_delim_.size(); ++i) {
        if (line[i] != static_cast<uint8_t>(close_delim_[i])) return false;
    }
    // Optional trailing whitespace
    for (size_t i = close_delim_.size(); i < line.size(); ++i) {
        if (line[i] != ' ' && line[i] != '\t') return false;
    }
    return true;
}

} // namespace mailguard