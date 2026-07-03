// mime_sniffer.h – Multi-layered MIME type detection (anti-spoofing)
#ifndef MAILGUARD_MIME_SNIFFER_H
#define MAILGUARD_MIME_SNIFFER_H
#include <cstdint>
#include <string>
namespace mailguard {
enum class sniff_source { MAGIC, EXTENSION, HEADER, DEFAULT };
struct sniff_result {
    std::string mime_type;
    sniff_source source;
    int confidence; // 0-100
};
sniff_result sniff_mime(const uint8_t* data, size_t size,
                        const std::string& filename = "",
                        const std::string& content_type_header = "");
std::string safe_mime_type(const uint8_t* data, size_t size,
                           const std::string& filename = "");
}
#endif
