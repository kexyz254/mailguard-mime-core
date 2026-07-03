// magic_byte_detector.cc – Magic byte signatures for common file types
#include "mailguard/magic_byte_detector.h"
#include <cstring>
#include <string>

namespace mailguard {

struct magic_entry {
    const uint8_t* magic;
    size_t len;
    size_t offset;
    const char* mime;
};

static const magic_entry magic_db[] = {
    {(const uint8_t*)"\xFF\xD8\xFF", 3, 0, "image/jpeg"},
    {(const uint8_t*)"\x89PNG\r\n\x1A\n", 8, 0, "image/png"},
    {(const uint8_t*)"GIF87a", 6, 0, "image/gif"},
    {(const uint8_t*)"GIF89a", 6, 0, "image/gif"},
    {(const uint8_t*)"%PDF", 4, 0, "application/pdf"},
    {(const uint8_t*)"PK\x03\x04", 4, 0, "application/zip"},
    {(const uint8_t*)"Rar!\x1A\x07\x00", 7, 0, "application/x-rar-compressed"},
    {(const uint8_t*)"\x1F\x8B\x08", 3, 0, "application/gzip"},
    {(const uint8_t*)"BZh", 3, 0, "application/x-bzip2"},
    {(const uint8_t*)"\x42\x5A\x68", 3, 0, "application/x-bzip2"},
    {(const uint8_t*)"\x1F\x9D", 2, 0, "application/x-compress"},
    {(const uint8_t*)"\x1F\xA0", 2, 0, "application/x-compress"},
    {(const uint8_t*)"\x7F\x45\x4C\x46", 4, 0, "application/x-elf"},
    {(const uint8_t*)"MZ", 2, 0, "application/x-msdownload"},
    {(const uint8_t*)"\xCA\xFE\xBA\xBE", 4, 0, "application/java-vm"},
    {(const uint8_t*)"\x00\x00\x01\xBA", 4, 0, "video/mpeg"},
    {(const uint8_t*)"\x00\x00\x01\xB3", 4, 0, "video/mpeg"},
    {(const uint8_t*)"RIFF", 4, 0, "audio/x-wav"},
    {(const uint8_t*)"OggS", 4, 0, "audio/ogg"},
    {(const uint8_t*)"fLaC", 4, 0, "audio/flac"},
    {(const uint8_t*)"ID3", 3, 0, "audio/mpeg"},
    {(const uint8_t*)"\xFF\xFB", 2, 0, "audio/mpeg"},
    {(const uint8_t*)"\xFF\xF3", 2, 0, "audio/mpeg"},
    {(const uint8_t*)"\xFF\xF2", 2, 0, "audio/mpeg"},
    {(const uint8_t*)"BM", 2, 0, "image/bmp"},
    {(const uint8_t*)"\x00\x00\x01\x00", 4, 0, "image/x-icon"},
    {(const uint8_t*)"8BPS", 4, 0, "image/vnd.adobe.photoshop"},
    {(const uint8_t*)"\x25\x21", 2, 0, "application/postscript"},
    {(const uint8_t*)"\x25\x50\x53", 3, 0, "application/postscript"},
    {(const uint8_t*)"\x25\x21\x50\x53", 4, 0, "application/postscript"},
    {(const uint8_t*)"\xD0\xCF\x11\xE0\xA1\xB1\x1A\xE1", 8, 0, "application/msword"},
    {(const uint8_t*)"\xEC\xA5\xC1\x00", 4, 512, "application/msword"},
    {(const uint8_t*)"\x50\x4B\x03\x04\x14\x00\x06\x00", 8, 0, "application/vnd.openxmlformats-officedocument.wordprocessingml.document"},
    {(const uint8_t*)"\x50\x4B\x03\x04\x14\x00\x08\x00", 8, 0, "application/vnd.openxmlformats-officedocument.spreadsheetml.sheet"},
    {(const uint8_t*)"\x50\x4B\x03\x04\x14\x00\x0A\x00", 8, 0, "application/vnd.openxmlformats-officedocument.presentationml.presentation"},
    {(const uint8_t*)"\x3C\x3F\x78\x6D\x6C\x20", 6, 0, "application/xml"},
    {(const uint8_t*)"\x3C\x68\x74\x6D\x6C", 5, 0, "text/html"},
    {(const uint8_t*)"\x3C\x48\x54\x4D\x4C", 5, 0, "text/html"},
    {(const uint8_t*)"\x3C\x21\x44\x4F\x43\x54\x59\x50\x45\x20\x48\x54\x4D\x4C", 14, 0, "text/html"},
    {(const uint8_t*)"\x3C\x21\x44\x4F\x43\x54\x59\x50\x45\x20\x68\x74\x6D\x6C", 14, 0, "text/html"},
    {(const uint8_t*)"\x77\x4F\x46\x46", 4, 0, "font/woff"},
    {(const uint8_t*)"\x77\x4F\x46\x32", 4, 0, "font/woff2"},
    {(const uint8_t*)"\x1C\x00\x00\x00", 4, 0, "font/otf"},
    {(const uint8_t*)"\x00\x01\x00\x00", 4, 0, "font/ttf"},
    {(const uint8_t*)"\x74\x72\x75\x65", 4, 0, "font/ttf"},
    {(const uint8_t*)"\x00\x00\x01\x00", 4, 0, "font/ttf"},
    {(const uint8_t*)"\x52\x49\x46\x46", 4, 0, "video/x-msvideo"},
    {(const uint8_t*)"\x30\x26\xB2\x75\x8E\x66\xCF\x11", 8, 0, "video/x-ms-wmv"},
    {(const uint8_t*)"\x1A\x45\xDF\xA3", 4, 0, "video/x-matroska"},
    {(const uint8_t*)"\x66\x74\x79\x70\x69\x73\x6F\x6D", 8, 4, "video/mp4"},
    {(const uint8_t*)"\x66\x74\x79\x70\x6D\x70\x34\x32", 8, 4, "video/mp4"},
    {(const uint8_t*)"\x66\x74\x79\x70\x4D\x53\x4E\x56", 8, 4, "video/mp4"},
    {(const uint8_t*)"\x66\x74\x79\x70\x33\x67\x70", 7, 4, "video/3gpp"},
    {(const uint8_t*)"\x66\x74\x79\x70\x33\x67\x32", 7, 4, "video/3gpp2"},
    {(const uint8_t*)"\x00\x00\x00\x14\x66\x74\x79\x70\x71\x74\x20\x20", 12, 0, "video/quicktime"},
    {(const uint8_t*)"\x52\x49\x46\x46", 4, 0, "video/x-msvideo"},
    {(const uint8_t*)"\x30\x26\xB2\x75", 4, 0, "video/x-ms-asf"},
    {(const uint8_t*)"\x00\x00\x00\x18\x66\x74\x79\x70\x33\x67\x70\x35", 12, 0, "video/mp4"},
    {(const uint8_t*)"\x00\x00\x00\x20\x66\x74\x79\x70\x4D\x34\x41\x20", 12, 0, "audio/mp4"},
    {(const uint8_t*)"\x66\x4C\x61\x43\x00\x00\x00\x22", 8, 0, "audio/flac"},
    {(const uint8_t*)"\x49\x44\x33\x03\x00", 5, 0, "audio/mpeg"},
    {(const uint8_t*)"\x49\x44\x33\x04\x00", 5, 0, "audio/mpeg"},
    {(const uint8_t*)"\x4F\x67\x67\x53\x00\x02", 6, 0, "video/ogg"},
    {(const uint8_t*)"\x4F\x67\x67\x53\x00\x00", 6, 0, "audio/ogg"},
    {(const uint8_t*)"\x1A\x45\xDF\xA3\x93\x42\x82\x88", 8, 0, "video/x-matroska"},
    {(const uint8_t*)"\x38\x42\x50\x53", 4, 0, "image/vnd.adobe.photoshop"},
    {(const uint8_t*)"\x43\x57\x53\x08", 4, 0, "application/x-shockwave-flash"},
    {(const uint8_t*)"\x46\x57\x53\x08", 4, 0, "application/x-shockwave-flash"},
    {(const uint8_t*)"\x5A\x57\x53\x08", 4, 0, "application/x-shockwave-flash"},
    {(const uint8_t*)"\x43\x57\x53\x0C", 4, 0, "application/x-shockwave-flash"},
    {(const uint8_t*)"\x00\x00\x00\x0C\x6A\x50\x20\x20\x0D\x0A\x87\x0A", 12, 0, "image/jp2"},
    {(const uint8_t*)"\x00\x00\x00\x0C\x6A\x50\x1A\x1A\x0D\x0A\x87\x0A", 12, 0, "image/jpx"},
    {(const uint8_t*)"\x00\x00\x00\x0C\x6A\x50\x20\x20\x0D\x0A\x87\x0A", 12, 0, "image/jpm"},
    {(const uint8_t*)"\x3C\x3F\x78\x70\x61\x63\x6B\x65\x74\x20", 10, 0, "application/x-xpinstall"},
    {(const uint8_t*)"\x50\x4B\x03\x04", 4, 0, "application/vnd.android.package-archive"},
    {(const uint8_t*)"\x50\x4B\x05\x06", 4, 0, "application/zip"},
    {(const uint8_t*)"\x50\x4B\x07\x08", 4, 0, "application/zip"},
    {(const uint8_t*)"\x52\x61\x72\x21\x1A\x07\x00", 7, 0, "application/x-rar-compressed"},
    {(const uint8_t*)"\x52\x61\x72\x21\x1A\x07\x01\x00", 8, 0, "application/x-rar-compressed"},
    {(const uint8_t*)"\x37\x7A\xBC\xAF\x27\x1C", 6, 0, "application/x-7z-compressed"},
    {(const uint8_t*)"\xFD\x37\x7A\x58\x5A\x00", 6, 0, "application/x-xz"},
    {(const uint8_t*)"\x42\x5A\x68\x39\x31\x41\x59\x26\x53\x59", 10, 0, "application/x-bzip2"},
    {(const uint8_t*)"\x1F\x8B\x08\x00", 4, 0, "application/gzip"},
    {(const uint8_t*)"\x1F\x8B\x08\x08", 4, 0, "application/gzip"},
    {(const uint8_t*)"\x75\x73\x74\x61\x72\x00\x30\x30", 8, 257, "application/x-tar"},
    {(const uint8_t*)"\x75\x73\x74\x61\x72\x20\x20\x00", 8, 257, "application/x-tar"},
    {(const uint8_t*)"\x21\x3C\x61\x72\x63\x68\x3E\x0A", 8, 0, "application/x-debian-package"},
    {(const uint8_t*)"\xED\xAB\xEE\xDB", 4, 0, "application/x-rpm"},
    {(const uint8_t*)"\x3C\x3F\x78\x6D\x6C", 5, 0, "application/xml"},
    {(const uint8_t*)"\x00\x61\x73\x6D", 4, 0, "application/wasm"},
    {nullptr, 0, 0, nullptr}
};

std::string detect_mime_by_magic(const uint8_t* data, size_t size) {
    for (const magic_entry* e = magic_db; e->magic != nullptr; ++e) {
        if (e->offset + e->len > size) continue;
        if (memcmp(data + e->offset, e->magic, e->len) == 0) {
            return e->mime;
        }
    }
    return "application/octet-stream";
}

} // namespace mailguard
