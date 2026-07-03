// mime_lookup_tables.cc – Comprehensive MIME type and charset lookup tables
#include <string>
#include <unordered_map>

namespace mailguard {
namespace tables {

const std::unordered_map<std::string, std::string> extension_to_mime = {
    // Audio
    {"aac","audio/aac"},{"aif","audio/x-aiff"},{"aifc","audio/x-aiff"},{"aiff","audio/x-aiff"},
    {"au","audio/basic"},{"flac","audio/flac"},{"m3u","audio/x-mpegurl"},{"m4a","audio/mp4"},
    {"m4b","audio/mp4"},{"m4p","audio/mp4"},{"mid","audio/midi"},{"midi","audio/midi"},
    {"mp2","audio/mpeg"},{"mp3","audio/mpeg"},{"mpga","audio/mpeg"},{"oga","audio/ogg"},
    {"ogg","audio/ogg"},{"ra","audio/x-realaudio"},{"ram","audio/x-pn-realaudio"},
    {"wav","audio/x-wav"},{"wma","audio/x-ms-wma"},
    // Image
    {"bmp","image/bmp"},{"gif","image/gif"},{"ico","image/x-icon"},{"jpeg","image/jpeg"},
    {"jpg","image/jpeg"},{"png","image/png"},{"svg","image/svg+xml"},{"tif","image/tiff"},
    {"tiff","image/tiff"},{"webp","image/webp"},{"heic","image/heic"},{"heif","image/heif"},
    {"avif","image/avif"},{"psd","image/vnd.adobe.photoshop"},
    // Video
    {"avi","video/x-msvideo"},{"flv","video/x-flv"},{"h264","video/h264"},{"m4v","video/mp4"},
    {"mkv","video/x-matroska"},{"mov","video/quicktime"},{"mp4","video/mp4"},{"mpeg","video/mpeg"},
    {"mpg","video/mpeg"},{"ogv","video/ogg"},{"qt","video/quicktime"},{"ts","video/mp2t"},
    {"webm","video/webm"},{"wmv","video/x-ms-wmv"},{"3gp","video/3gpp"},{"3g2","video/3gpp2"},
    // Text
    {"asc","text/plain"},{"conf","text/plain"},{"css","text/css"},{"csv","text/csv"},
    {"htm","text/html"},{"html","text/html"},{"ics","text/calendar"},{"ini","text/plain"},
    {"js","text/javascript"},{"json","application/json"},{"log","text/plain"},{"md","text/markdown"},
    {"rtf","application/rtf"},{"rtx","text/richtext"},{"sgm","text/sgml"},{"sgml","text/sgml"},
    {"txt","text/plain"},{"vcf","text/x-vcard"},{"vcs","text/x-vcalendar"},{"xml","application/xml"},
    {"yaml","text/yaml"},{"yml","text/yaml"},
    // Application
    {"ai","application/postscript"},{"atom","application/atom+xml"},{"bin","application/octet-stream"},
    {"bz","application/x-bzip"},{"bz2","application/x-bzip2"},{"class","application/java-vm"},
    {"dat","application/octet-stream"},{"db","application/octet-stream"},{"dll","application/x-msdownload"},
    {"doc","application/msword"},{"docx","application/vnd.openxmlformats-officedocument.wordprocessingml.document"},
    {"dot","application/msword"},{"dtd","application/xml-dtd"},{"dvi","application/x-dvi"},
    {"eml","message/rfc822"},{"eps","application/postscript"},{"epub","application/epub+zip"},
    {"exe","application/x-msdownload"},{"gz","application/gzip"},{"jar","application/java-archive"},
    {"jsonld","application/ld+json"},{"mdb","application/x-msaccess"},{"mht","message/rfc822"},
    {"mhtml","message/rfc822"},{"msi","application/x-msdownload"},{"odp","application/vnd.oasis.opendocument.presentation"},
    {"ods","application/vnd.oasis.opendocument.spreadsheet"},{"odt","application/vnd.oasis.opendocument.text"},
    {"otf","font/otf"},{"pdf","application/pdf"},{"php","application/x-httpd-php"},
    {"pot","application/vnd.ms-powerpoint"},{"pps","application/vnd.ms-powerpoint"},
    {"ppt","application/vnd.ms-powerpoint"},{"pptx","application/vnd.openxmlformats-officedocument.presentationml.presentation"},
    {"ps","application/postscript"},{"rar","application/x-rar-compressed"},{"rdf","application/rdf+xml"},
    {"rpm","application/x-redhat-package-manager"},{"rss","application/rss+xml"},
    {"sh","application/x-sh"},{"sit","application/x-stuffit"},{"swf","application/x-shockwave-flash"},
    {"tar","application/x-tar"},{"tex","application/x-tex"},{"texi","application/x-texinfo"},
    {"texinfo","application/x-texinfo"},{"tgz","application/x-gzip"},{"torrent","application/x-bittorrent"},
    {"ttf","font/ttf"},{"vsd","application/vnd.visio"},{"wiz","application/msword"},
    {"woff","font/woff"},{"woff2","font/woff2"},{"xhtml","application/xhtml+xml"},
    {"xla","application/vnd.ms-excel"},{"xls","application/vnd.ms-excel"},
    {"xlsx","application/vnd.openxmlformats-officedocument.spreadsheetml.sheet"},
    {"xlt","application/vnd.ms-excel"},{"xsl","application/xml"},{"xslt","application/xslt+xml"},
    {"zip","application/zip"},{"7z","application/x-7z-compressed"},{"apk","application/vnd.android.package-archive"},
    {"deb","application/x-debian-package"},{"dmg","application/x-apple-diskimage"},
    {"iso","application/x-iso9660-image"},
    // Font
    {"otf","font/otf"},{"ttf","font/ttf"},{"woff","font/woff"},{"woff2","font/woff2"},
    // Chemical
    {"xyz","chemical/x-xyz"},
    // Message
    {"eml","message/rfc822"},{"mht","message/rfc822"},{"mhtml","message/rfc822"},
    // Model
    {"gltf","model/gltf+json"},{"glb","model/gltf-binary"},{"obj","model/obj"},
    {"stl","model/stl"},{"vrml","model/vrml"}
};

const std::unordered_map<std::string, std::string> mime_to_extension = {
    {"audio/aac","aac"},{"audio/midi","midi"},{"audio/mpeg","mp3"},
    {"audio/ogg","oga"},{"audio/wav","wav"},{"audio/webm","weba"},
    {"audio/x-aiff","aif"},{"audio/x-ms-wma","wma"},{"audio/x-realaudio","ra"},
    {"image/bmp","bmp"},{"image/gif","gif"},{"image/jpeg","jpg"},
    {"image/png","png"},{"image/svg+xml","svg"},{"image/tiff","tif"},
    {"image/webp","webp"},{"image/x-icon","ico"},{"image/heic","heic"},
    {"image/avif","avif"},
    {"video/mp4","mp4"},{"video/mpeg","mpeg"},{"video/ogg","ogv"},
    {"video/quicktime","mov"},{"video/webm","webm"},{"video/x-matroska","mkv"},
    {"video/x-ms-wmv","wmv"},{"video/x-flv","flv"},
    {"text/css","css"},{"text/csv","csv"},{"text/html","html"},
    {"text/javascript","js"},{"text/plain","txt"},{"text/richtext","rtx"},
    {"text/xml","xml"},{"text/yaml","yaml"},
    {"application/atom+xml","atom"},{"application/epub+zip","epub"},
    {"application/gzip","gz"},{"application/java-archive","jar"},
    {"application/json","json"},{"application/ld+json","jsonld"},
    {"application/msword","doc"},{"application/octet-stream","bin"},
    {"application/ogg","ogx"},{"application/pdf","pdf"},
    {"application/postscript","ps"},{"application/rar","rar"},
    {"application/rss+xml","rss"},{"application/rtf","rtf"},
    {"application/zip","zip"},{"application/x-7z-compressed","7z"},
    {"application/x-bzip","bz"},{"application/x-bzip2","bz2"},
    {"application/x-sh","sh"},{"application/x-shockwave-flash","swf"},
    {"application/x-tar","tar"},{"application/xhtml+xml","xhtml"},
    {"application/xslt+xml","xslt"},
    {"application/vnd.ms-excel","xls"},{"application/vnd.ms-powerpoint","ppt"},
    {"application/vnd.oasis.opendocument.text","odt"},
    {"application/vnd.oasis.opendocument.spreadsheet","ods"},
    {"application/vnd.oasis.opendocument.presentation","odp"},
    {"application/vnd.openxmlformats-officedocument.wordprocessingml.document","docx"},
    {"application/vnd.openxmlformats-officedocument.spreadsheetml.sheet","xlsx"},
    {"application/vnd.openxmlformats-officedocument.presentationml.presentation","pptx"},
    {"font/otf","otf"},{"font/ttf","ttf"},{"font/woff","woff"},{"font/woff2","woff2"},
    {"message/rfc822","eml"}
};

const std::unordered_map<std::string, std::string> charset_aliases = {
    {"utf-8","UTF-8"},{"utf8","UTF-8"},{"utf-16","UTF-16"},{"utf-16be","UTF-16BE"},
    {"utf-16le","UTF-16LE"},{"utf-32","UTF-32"},{"utf-32be","UTF-32BE"},{"utf-32le","UTF-32LE"},
    {"iso-8859-1","ISO-8859-1"},{"latin1","ISO-8859-1"},{"iso8859-1","ISO-8859-1"},
    {"iso-8859-2","ISO-8859-2"},{"latin2","ISO-8859-2"},{"iso8859-2","ISO-8859-2"},
    {"iso-8859-3","ISO-8859-3"},{"latin3","ISO-8859-3"},{"iso8859-3","ISO-8859-3"},
    {"iso-8859-4","ISO-8859-4"},{"latin4","ISO-8859-4"},{"iso8859-4","ISO-8859-4"},
    {"iso-8859-5","ISO-8859-5"},{"cyrillic","ISO-8859-5"},{"iso8859-5","ISO-8859-5"},
    {"iso-8859-6","ISO-8859-6"},{"arabic","ISO-8859-6"},{"iso8859-6","ISO-8859-6"},
    {"iso-8859-7","ISO-8859-7"},{"greek","ISO-8859-7"},{"iso8859-7","ISO-8859-7"},
    {"iso-8859-8","ISO-8859-8"},{"hebrew","ISO-8859-8"},{"iso8859-8","ISO-8859-8"},
    {"iso-8859-9","ISO-8859-9"},{"turkish","ISO-8859-9"},{"iso8859-9","ISO-8859-9"},
    {"iso-8859-10","ISO-8859-10"},{"iso8859-10","ISO-8859-10"},
    {"iso-8859-11","ISO-8859-11"},{"iso8859-11","ISO-8859-11"},
    {"iso-8859-13","ISO-8859-13"},{"iso8859-13","ISO-8859-13"},
    {"iso-8859-14","ISO-8859-14"},{"iso8859-14","ISO-8859-14"},
    {"iso-8859-15","ISO-8859-15"},{"iso8859-15","ISO-8859-15"},
    {"iso-8859-16","ISO-8859-16"},{"iso8859-16","ISO-8859-16"},
    {"windows-1250","WINDOWS-1250"},{"windows-1251","WINDOWS-1251"},
    {"windows-1252","WINDOWS-1252"},{"windows-1253","WINDOWS-1253"},
    {"windows-1254","WINDOWS-1254"},{"windows-1255","WINDOWS-1255"},
    {"windows-1256","WINDOWS-1256"},{"windows-1257","WINDOWS-1257"},
    {"windows-1258","WINDOWS-1258"},
    {"koi8-r","KOI8-R"},{"koi8-u","KOI8-U"},{"koi8-ru","KOI8-RU"},
    {"macintosh","MACINTOSH"},{"mac","MACINTOSH"},
    {"shift_jis","SHIFT_JIS"},{"shift-jis","SHIFT_JIS"},{"sjis","SHIFT_JIS"},
    {"euc-jp","EUC-JP"},{"eucjp","EUC-JP"},{"euc-kr","EUC-KR"},{"euckr","EUC-KR"},
    {"gb2312","GB2312"},{"gbk","GBK"},{"gb18030","GB18030"},
    {"big5","BIG5"},{"big5-hkscs","BIG5-HKSCS"},
    {"tis-620","TIS-620"},{"tis620","TIS-620"},
    {"us-ascii","US-ASCII"},{"ascii","US-ASCII"},{"ansi_x3.4-1968","US-ASCII"},
    {"iso-2022-jp","ISO-2022-JP"},{"iso-2022-kr","ISO-2022-KR"}
};

} // namespace tables
} // namespace mailguard

// Additional security-critical MIME types and extensions
const std::unordered_map<std::string, std::string> security_risky_types = {
    {"application/x-msdownload", "executable"}, {"application/x-msdos-program", "executable"},
    {"application/x-ms-shortcut", "shortcut"}, {"application/x-msi", "installer"},
    {"application/x-java-applet", "applet"}, {"application/x-java-jnlp-file", "jnlp"},
    {"application/x-shockwave-flash", "flash"}, {"application/x-silverlight-app", "silverlight"},
    {"text/html", "html"}, {"text/javascript", "script"}, {"application/javascript", "script"},
    {"text/vbscript", "script"}, {"text/xml", "xml"}, {"application/xml", "xml"},
    {"application/xhtml+xml", "html"}, {"image/svg+xml", "svg"},
    {"application/pdf", "pdf"}, {"application/postscript", "ps"},
    {"application/x-iso9660-image", "iso"}, {"application/x-raw-disk-image", "diskimage"},
    {"application/x-apple-diskimage", "dmg"}, {"application/vnd.ms-htmlhelp", "chm"},
    {"application/x-msmetafile", "emf"}, {"application/x-msbinder", "msi"}
};

// Mapping from MIME type to file extension (reverse of earlier table)
const std::unordered_map<std::string, std::string> mime_to_extension_extended = {
    {"image/jpeg","jpg"},{"image/png","png"},{"image/gif","gif"},{"image/bmp","bmp"},
    {"image/tiff","tiff"},{"image/webp","webp"},{"image/svg+xml","svg"},
    {"audio/mpeg","mp3"},{"audio/mp4","m4a"},{"audio/ogg","ogg"},{"audio/wav","wav"},
    {"audio/flac","flac"},{"audio/aac","aac"},
    {"video/mp4","mp4"},{"video/mpeg","mpeg"},{"video/ogg","ogv"},{"video/quicktime","mov"},
    {"video/webm","webm"},{"video/x-msvideo","avi"},{"video/x-ms-wmv","wmv"},
    {"text/plain","txt"},{"text/html","html"},{"text/css","css"},{"text/csv","csv"},
    {"text/javascript","js"},{"text/xml","xml"},
    {"application/pdf","pdf"},{"application/zip","zip"},{"application/gzip","gz"},
    {"application/x-tar","tar"},{"application/x-7z-compressed","7z"},
    {"application/x-rar-compressed","rar"},{"application/x-bzip2","bz2"},
    {"application/msword","doc"},{"application/vnd.ms-excel","xls"},
    {"application/vnd.ms-powerpoint","ppt"},
    {"application/vnd.openxmlformats-officedocument.wordprocessingml.document","docx"},
    {"application/vnd.openxmlformats-officedocument.spreadsheetml.sheet","xlsx"},
    {"application/vnd.openxmlformats-officedocument.presentationml.presentation","pptx"},
    {"application/vnd.oasis.opendocument.text","odt"},
    {"application/vnd.oasis.opendocument.spreadsheet","ods"},
    {"application/vnd.oasis.opendocument.presentation","odp"},
    {"font/ttf","ttf"},{"font/otf","otf"},{"font/woff","woff"},{"font/woff2","woff2"},
    {"message/rfc822","eml"},{"application/epub+zip","epub"},
    {"application/java-archive","jar"},{"application/x-msdownload","exe"},
    {"application/x-debian-package","deb"},{"application/x-apple-diskimage","dmg"},
    {"application/x-iso9660-image","iso"},{"application/vnd.android.package-archive","apk"}
};
