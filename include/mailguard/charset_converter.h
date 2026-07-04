#include <cstddef>
#include <cstdint>
// charset_converter.h – Charset validation, detection, and normalisation
#ifndef MAILGUARD_CHARSET_CONVERTER_H
#define MAILGUARD_CHARSET_CONVERTER_H
#include <string>
#include <vector>
namespace mailguard {
bool is_valid_utf8(const uint8_t* data, size_t size);
std::string normalise_charset_label(const std::string& label);
bool is_ascii_compatible(const std::string& charset);
std::vector<std::string> supported_charsets();
}
#endif
