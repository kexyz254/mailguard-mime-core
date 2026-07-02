// line_reader.cc - MailGuard MIME Core implementation

#include "mailguard/line_reader.h"
#include <algorithm>
#include <cstddef>

namespace mailguard {

std::optional<byte_view> line_reader::next_line() {
    if (remaining_.empty()) return std::nullopt;

    const uint8_t* pos = remaining_.data();
    const size_t len = remaining_.size();

    // Find the end of the line within the limit
    size_t scan = 0;
    size_t line_end = 0;
    bool found = false;

    while (scan < len && scan < kMaxLineLength) {
        if (pos[scan] == '\n') {
            line_end = scan;
            found = true;
            ++scan;         // consume LF
            break;
        }
        if (pos[scan] == '\r') {
            line_end = scan;
            found = true;
            ++scan;         // consume CR
            // Check for CRLF
            if (scan < len && pos[scan] == '\n') ++scan;
            break;
        }
        ++scan;
    }

    // If we hit the length limit without finding a terminator
    if (!found && scan == kMaxLineLength) {
        // Truncate at the limit, discard the scanned bytes
        line_end = scan;   // scan == kMaxLineLength
    } else if (!found) {
        // No terminator found and end of buffer reached
        line_end = scan;   // entire remaining input is the last line
    }

    byte_view line = remaining_.subview(0, line_end);

    // Advance the remaining view past the line and its terminator
    if (found) {
        // scan points past the terminator
        remaining_ = remaining_.subview(scan, len - scan);
    } else {
        // consumed everything
        remaining_ = byte_view();
    }

    return line;
}

} // namespace mailguard