#include "mailguard/charset_converter.h"

#include <cstdint>
#include <algorithm>
#include <cctype>
#include <string>
#include <vector>
#include <unordered_map>
#include <unordered_set>

namespace mailguard {

bool is_valid_utf8(const uint8_t* data, size_t size) {
    for (size_t i = 0; i < size; ++i) {
        uint8_t c = data[i];
        if (c <= 0x7F) continue;
        size_t len;
        if ((c & 0xE0) == 0xC0) len = 2;
        else if ((c & 0xF0) == 0xE0) len = 3;
        else if ((c & 0xF8) == 0xF0) len = 4;
        else return false;
        if (i + len > size) return false;
        for (size_t j = 1; j < len; ++j) {
            if ((data[i + j] & 0xC0) != 0x80) return false;
        }
        // Check overlong sequences
        if (len == 2 && ((data[i] & 0x1F) < 2)) return false;
        if (len == 3 && data[i] == 0xE0 && data[i+1] < 0xA0) return false;
        if (len == 4 && data[i] == 0xF0 && data[i+1] < 0x90) return false;
        // Check surrogate range (U+D800 - U+DFFF)
        if (len == 3 && ((data[i] & 0xF) == 0xD) && (data[i+1] & 0x20) == 0x20) return false;
        i += len - 1;
    }
    return true;
}

std::string normalise_charset_label(const std::string& label) {
    std::string lower;
    for (char c : label) if (!std::isspace(c)) lower.push_back(static_cast<char>(std::tolower(c)));
    static const std::unordered_map<std::string, std::string> alias = {
        {"utf8","UTF-8"},{"utf-8","UTF-8"},{"utf16","UTF-16"},{"utf-16","UTF-16"},
        {"utf16be","UTF-16BE"},{"utf-16be","UTF-16BE"},{"utf16le","UTF-16LE"},
        {"iso-8859-1","ISO-8859-1"},{"iso8859-1","ISO-8859-1"},{"latin1","ISO-8859-1"},
        {"iso-8859-2","ISO-8859-2"},{"latin2","ISO-8859-2"},{"iso-8859-3","ISO-8859-3"},
        {"latin3","ISO-8859-3"},{"iso-8859-4","ISO-8859-4"},{"latin4","ISO-8859-4"},
        {"iso-8859-5","ISO-8859-5"},{"cyrillic","ISO-8859-5"},{"iso-8859-6","ISO-8859-6"},
        {"arabic","ISO-8859-6"},{"iso-8859-7","ISO-8859-7"},{"greek","ISO-8859-7"},
        {"iso-8859-8","ISO-8859-8"},{"hebrew","ISO-8859-8"},{"iso-8859-9","ISO-8859-9"},
        {"turkish","ISO-8859-9"},{"iso-8859-10","ISO-8859-10"},{"iso-8859-11","ISO-8859-11"},
        {"iso-8859-13","ISO-8859-13"},{"iso-8859-14","ISO-8859-14"},{"iso-8859-15","ISO-8859-15"},
        {"iso-8859-16","ISO-8859-16"},{"windows-1250","WINDOWS-1250"},
        {"windows-1251","WINDOWS-1251"},{"windows-1252","WINDOWS-1252"},
        {"windows-1253","WINDOWS-1253"},{"windows-1254","WINDOWS-1254"},
        {"windows-1255","WINDOWS-1255"},{"windows-1256","WINDOWS-1256"},
        {"windows-1257","WINDOWS-1257"},{"windows-1258","WINDOWS-1258"},
        {"koi8-r","KOI8-R"},{"koi8-u","KOI8-U"},{"shift_jis","SHIFT_JIS"},
        {"shift-jis","SHIFT_JIS"},{"sjis","SHIFT_JIS"},{"euc-jp","EUC-JP"},
        {"euc-kr","EUC-KR"},{"gb2312","GB2312"},{"gbk","GBK"},{"gb18030","GB18030"},
        {"big5","BIG5"},{"tis-620","TIS-620"},{"us-ascii","US-ASCII"},{"ascii","US-ASCII"}
    };
    auto it = alias.find(lower);
    return (it != alias.end()) ? it->second : lower;
}

bool is_ascii_compatible(const std::string& charset) {
    std::string norm = normalise_charset_label(charset);
    static const std::unordered_set<std::string> compatible = {
        "US-ASCII", "UTF-8", "ISO-8859-1", "ISO-8859-2", "ISO-8859-3",
        "ISO-8859-4", "ISO-8859-5", "ISO-8859-6", "ISO-8859-7", "ISO-8859-8",
        "ISO-8859-9", "ISO-8859-10", "ISO-8859-11", "ISO-8859-13", "ISO-8859-14",
        "ISO-8859-15", "ISO-8859-16", "WINDOWS-1250", "WINDOWS-1251",
        "WINDOWS-1252", "WINDOWS-1253", "WINDOWS-1254", "WINDOWS-1255",
        "WINDOWS-1256", "WINDOWS-1257", "WINDOWS-1258", "KOI8-R", "KOI8-U",
        "SHIFT_JIS", "EUC-JP", "EUC-KR", "GB2312", "GBK", "GB18030",
        "BIG5", "TIS-620"
    };
    return compatible.count(norm) > 0;
}

std::vector<std::string> supported_charsets() {
    return {
        "UTF-8", "UTF-16", "UTF-16BE", "UTF-16LE",
        "ISO-8859-1", "ISO-8859-2", "ISO-8859-3", "ISO-8859-4",
        "ISO-8859-5", "ISO-8859-6", "ISO-8859-7", "ISO-8859-8",
        "ISO-8859-9", "ISO-8859-10", "ISO-8859-11", "ISO-8859-13",
        "ISO-8859-14", "ISO-8859-15", "ISO-8859-16",
        "WINDOWS-1250", "WINDOWS-1251", "WINDOWS-1252", "WINDOWS-1253",
        "WINDOWS-1254", "WINDOWS-1255", "WINDOWS-1256", "WINDOWS-1257",
        "WINDOWS-1258", "KOI8-R", "KOI8-U", "SHIFT_JIS", "EUC-JP",
        "EUC-KR", "GB2312", "GBK", "GB18030", "BIG5", "TIS-620",
        "US-ASCII"
    };
}

} // namespace mailguard
