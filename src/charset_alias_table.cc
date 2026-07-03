// charset_alias_table.cc – Mapping of charset aliases to canonical names
#include "mailguard/charset_alias_table.h"
#include <string>
#include <unordered_map>
#include <algorithm>
#include <cctype>

namespace mailguard {

static std::string lower(const std::string& s) {
    std::string r = s;
    for (char& c : r) c = static_cast<char>(std::tolower(c));
    return r;
}

std::string resolve_charset_alias(const std::string& name) {
    static const std::unordered_map<std::string, std::string> alias = {
        {"utf8", "UTF-8"}, {"utf-8", "UTF-8"}, {"utf16", "UTF-16"}, {"utf-16", "UTF-16"},
        {"utf16be", "UTF-16BE"}, {"utf-16be", "UTF-16BE"}, {"utf16le", "UTF-16LE"},
        {"utf-16le", "UTF-16LE"}, {"utf32", "UTF-32"}, {"utf-32", "UTF-32"},
        {"iso-8859-1", "ISO-8859-1"}, {"iso8859-1", "ISO-8859-1"}, {"latin1", "ISO-8859-1"},
        {"iso-8859-2", "ISO-8859-2"}, {"latin2", "ISO-8859-2"}, {"iso8859-2", "ISO-8859-2"},
        {"iso-8859-3", "ISO-8859-3"}, {"latin3", "ISO-8859-3"}, {"iso8859-3", "ISO-8859-3"},
        {"iso-8859-4", "ISO-8859-4"}, {"latin4", "ISO-8859-4"}, {"iso8859-4", "ISO-8859-4"},
        {"iso-8859-5", "ISO-8859-5"}, {"cyrillic", "ISO-8859-5"}, {"iso8859-5", "ISO-8859-5"},
        {"iso-8859-6", "ISO-8859-6"}, {"arabic", "ISO-8859-6"}, {"iso8859-6", "ISO-8859-6"},
        {"iso-8859-7", "ISO-8859-7"}, {"greek", "ISO-8859-7"}, {"iso8859-7", "ISO-8859-7"},
        {"iso-8859-8", "ISO-8859-8"}, {"hebrew", "ISO-8859-8"}, {"iso8859-8", "ISO-8859-8"},
        {"iso-8859-9", "ISO-8859-9"}, {"turkish", "ISO-8859-9"}, {"iso8859-9", "ISO-8859-9"},
        {"iso-8859-10", "ISO-8859-10"}, {"iso8859-10", "ISO-8859-10"},
        {"iso-8859-11", "ISO-8859-11"}, {"iso8859-11", "ISO-8859-11"},
        {"iso-8859-13", "ISO-8859-13"}, {"iso8859-13", "ISO-8859-13"},
        {"iso-8859-14", "ISO-8859-14"}, {"iso8859-14", "ISO-8859-14"},
        {"iso-8859-15", "ISO-8859-15"}, {"iso8859-15", "ISO-8859-15"},
        {"iso-8859-16", "ISO-8859-16"}, {"iso8859-16", "ISO-8859-16"},
        {"windows-1250", "WINDOWS-1250"}, {"windows-1251", "WINDOWS-1251"},
        {"windows-1252", "WINDOWS-1252"}, {"windows-1253", "WINDOWS-1253"},
        {"windows-1254", "WINDOWS-1254"}, {"windows-1255", "WINDOWS-1255"},
        {"windows-1256", "WINDOWS-1256"}, {"windows-1257", "WINDOWS-1257"},
        {"windows-1258", "WINDOWS-1258"},
        {"koi8-r", "KOI8-R"}, {"koi8-u", "KOI8-U"}, {"koi8-ru", "KOI8-RU"},
        {"macintosh", "MACINTOSH"}, {"mac", "MACINTOSH"},
        {"shift_jis", "SHIFT_JIS"}, {"shift-jis", "SHIFT_JIS"}, {"sjis", "SHIFT_JIS"},
        {"windows-31j", "WINDOWS-31J"}, {"ms932", "WINDOWS-31J"},
        {"euc-jp", "EUC-JP"}, {"eucjp", "EUC-JP"}, {"euc-kr", "EUC-KR"}, {"euckr", "EUC-KR"},
        {"gb2312", "GB2312"}, {"gbk", "GBK"}, {"gb18030", "GB18030"},
        {"big5", "BIG5"}, {"big5-hkscs", "BIG5-HKSCS"},
        {"tis-620", "TIS-620"}, {"tis620", "TIS-620"},
        {"us-ascii", "US-ASCII"}, {"ascii", "US-ASCII"}, {"ansi_x3.4-1968", "US-ASCII"},
        {"iso-2022-jp", "ISO-2022-JP"}, {"iso-2022-kr", "ISO-2022-KR"},
        {"hz-gb-2312", "HZ-GB-2312"}, {"ibm850", "IBM850"}, {"ibm852", "IBM852"},
        {"ibm866", "IBM866"}, {"iso-2022-cn", "ISO-2022-CN"}, {"iso-2022-cn-ext", "ISO-2022-CN-EXT"},
        {"viscii", "VISCII"}, {"vps", "VPS"}, {"utf-7", "UTF-7"}
    };
    auto it = alias.find(lower(name));
    if (it != alias.end()) return it->second;
    // If not found, return the canonicalized input
    std::string canonical = name;
    for (char& c : canonical) c = static_cast<char>(std::tolower(c));
    return canonical;
}

} // namespace mailguard
