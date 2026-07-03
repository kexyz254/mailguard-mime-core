// magic_byte_detector.h – MIME type detection via magic bytes
#ifndef MAILGUARD_MAGIC_BYTE_DETECTOR_H
#define MAILGUARD_MAGIC_BYTE_DETECTOR_H
#include <cstdint>
#include <string>
namespace mailguard {
std::string detect_mime_by_magic(const uint8_t* data, size_t size);
}
#endif
