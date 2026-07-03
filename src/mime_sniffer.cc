#include "mailguard/mime_sniffer.h"
#include "mailguard/magic_byte_detector.h"
#include "mailguard/mime_type_utils.h"
#include <algorithm>
#include <cctype>
#include <string>
#include <unordered_map>

namespace mailguard {

namespace {
std::string ext_to_mime(const std::string& filename) {
    static const std::unordered_map<std::string, std::string> map = {
        {"jpg","image/jpeg"},{"jpeg","image/jpeg"},{"png","image/png"},{"gif","image/gif"},
        {"pdf","application/pdf"},{"zip","application/zip"},{"doc","application/msword"},
        {"docx","application/vnd.openxmlformats-officedocument.wordprocessingml.document"},
        {"xls","application/vnd.ms-excel"},{"xlsx","application/vnd.openxmlformats-officedocument.spreadsheetml.sheet"},
        {"ppt","application/vnd.ms-powerpoint"},{"pptx","application/vnd.openxmlformats-officedocument.presentationml.presentation"},
        {"txt","text/plain"},{"html","text/html"},{"htm","text/html"},{"css","text/css"},
        {"js","text/javascript"},{"json","application/json"},{"xml","application/xml"},
        {"mp3","audio/mpeg"},{"mp4","video/mp4"},{"avi","video/x-msvideo"},
        {"mov","video/quicktime"},{"wmv","video/x-ms-wmv"},{"flv","video/x-flv"},
        {"ogg","audio/ogg"},{"oga","audio/ogg"},{"ogv","video/ogg"},{"webm","video/webm"},
        {"wav","audio/x-wav"},{"flac","audio/flac"},{"aac","audio/aac"},
        {"ttf","font/ttf"},{"otf","font/otf"},{"woff","font/woff"},{"woff2","font/woff2"},
        {"svg","image/svg+xml"},{"ico","image/x-icon"},{"bmp","image/bmp"},
        {"tiff","image/tiff"},{"tif","image/tiff"},{"webp","image/webp"},
        {"rar","application/x-rar-compressed"},{"7z","application/x-7z-compressed"},
        {"gz","application/gzip"},{"tar","application/x-tar"},{"bz2","application/x-bzip2"},
        {"exe","application/x-msdownload"},{"dll","application/x-msdownload"},
        {"apk","application/vnd.android.package-archive"},{"iso","application/x-iso9660-image"}
    };
    std::string ext;
    size_t dot = filename.find_last_of('.');
    if (dot != std::string::npos) ext = filename.substr(dot + 1);
    for (auto& c : ext) c = static_cast<char>(std::tolower(c));
    auto it = map.find(ext);
    return (it != map.end()) ? it->second : "application/octet-stream";
}

int mime_match_score(const std::string& a, const std::string& b) {
    std::string na = normalise_mime_type(a), nb = normalise_mime_type(b);
    if (na == nb) return 100;
    size_t sa = na.find('/'), sb = nb.find('/');
    if (sa != std::string::npos && sb != std::string::npos) {
        if (na.substr(0, sa) == nb.substr(0, sb)) return 50; // same top-level type
    }
    return 0;
}
} // anonymous namespace

sniff_result sniff_mime(const uint8_t* data, size_t size,
                        const std::string& filename,
                        const std::string& content_type_header) {
    sniff_result magic_result;
    magic_result.mime_type = detect_mime_by_magic(data, size);
    magic_result.source = sniff_source::MAGIC;
    magic_result.confidence = (magic_result.mime_type != "application/octet-stream") ? 90 : 0;

    sniff_result ext_result;
    ext_result.mime_type = ext_to_mime(filename);
    ext_result.source = sniff_source::EXTENSION;
    ext_result.confidence = (!filename.empty() && ext_result.mime_type != "application/octet-stream") ? 70 : 0;

    sniff_result header_result;
    if (!content_type_header.empty()) {
        header_result.mime_type = normalise_mime_type(content_type_header);
        header_result.source = sniff_source::HEADER;
        header_result.confidence = 60;
    } else {
        header_result.mime_type = "application/octet-stream";
        header_result.source = sniff_source::HEADER;
        header_result.confidence = 0;
    }

    // If magic and extension agree, high confidence
    if (magic_result.confidence > 0 && ext_result.confidence > 0 &&
        mime_match_score(magic_result.mime_type, ext_result.mime_type) >= 50) {
        return {magic_result.mime_type, sniff_source::MAGIC, 95};
    }

    // If magic says something specific, trust it over extension
    if (magic_result.confidence > 0) return magic_result;

    // Extension with header agreement
    if (ext_result.confidence > 0 && header_result.confidence > 0 &&
        mime_match_score(ext_result.mime_type, header_result.mime_type) >= 50) {
        return {ext_result.mime_type, sniff_source::EXTENSION, 80};
    }

    // Fall back to highest confidence non-default
    if (ext_result.confidence > 0) return ext_result;
    if (header_result.confidence > 0) return header_result;
    return magic_result;
}

std::string safe_mime_type(const uint8_t* data, size_t size,
                           const std::string& filename) {
    sniff_result res = sniff_mime(data, size, filename);
    if (res.confidence >= 50) return res.mime_type;
    return "application/octet-stream";
}

} // namespace mailguard
