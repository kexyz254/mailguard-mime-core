// mime_encoded_word.h - MailGuard MIME Core
// RFC 2047 encoded-word decoder.

#ifndef MAILGUARD_MIME_ENCODED_WORD_H
#define MAILGUARD_MIME_ENCODED_WORD_H

#include <string>
#include <vector>

namespace mailguard {

struct encoded_word {
    std::string charset;
    char encoding;   // 'B' or 'Q'
    std::string text; // decoded text
};

// Decode all =?charset?enc?text?= tokens in the input.
std::vector<encoded_word> decode_encoded_words(const std::string& input);

} // namespace mailguard

#endif // MAILGUARD_MIME_ENCODED_WORD_H