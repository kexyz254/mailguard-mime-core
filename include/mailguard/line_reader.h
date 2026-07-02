// line_reader.h - MailGuard MIME Core
// Incremental line splitter over a raw byte_view.
// Handles CRLF, LF, and CR line endings, enforces maximum line length,
// and returns each line as a byte_view without copying.

#ifndef MAILGUARD_LINE_READER_H
#define MAILGUARD_LINE_READER_H

#include "mailguard/byte_view.h"
#include <cstddef>
#include <optional>

namespace mailguard {

class line_reader {
public:
    // Maximum line length (prevent memory exhaustion)
    static constexpr size_t kMaxLineLength = 8192;

    explicit line_reader(byte_view input) noexcept
        : remaining_(input) {}

    // Return the next line (without the line terminator) or std::nullopt
    // when the input is exhausted. A line that exceeds kMaxLineLength is
    // truncated and returned; the next call will resume from the truncation
    // point (the caller can detect truncation via the returned length).
    std::optional<byte_view> next_line();

private:
    byte_view remaining_;
};

} // namespace mailguard

#endif // MAILGUARD_LINE_READER_H