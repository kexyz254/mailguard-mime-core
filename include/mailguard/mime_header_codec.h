// mime_header_codec.h – RFC 2047 header encoder/decoder
#ifndef MAILGUARD_MIME_HEADER_CODEC_H
#define MAILGUARD_MIME_HEADER_CODEC_H
#include <string>
#include <vector>
#include <utility>

namespace mailguard {

enum class mime_encoding { Q, B };

// Result of decoding an RFC 2047 encoded word
struct decoded_word {
    std::string charset;   // e.g., "utf-8"
    mime_encoding encoding; // Q or B
    std::string text;      // decoded UTF-8 text
};

// Decode all "=?charset?encoding?encoded_text?=" tokens in a header value.
std::vector<decoded_word> decode_header(const std::string& header_value);

// Encode a word using RFC 2047 if it contains non-ASCII characters.
// Returns either the original ASCII word or a full =?...?= token.
std::string encode_word(const std::string& word, const std::string& charset = "UTF-8",
                        mime_encoding enc = mime_encoding::B);

// Encode an entire phrase (multiple words) for use in a header.
std::string encode_phrase(const std::string& phrase, const std::string& charset = "UTF-8");

} // namespace mailguard
#endif // MAILGUARD_MIME_HEADER_CODEC_H
