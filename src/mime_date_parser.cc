// mime_date_parser.cc - MailGuard MIME Core implementation
// RFC 5322 date-time parser with timezone support.

#include "mailguard/mime_date_parser.h"
#include <cctype>
#include <cstdlib>
#include <cstring>
#include <string>
#include <optional>

namespace mailguard {

namespace {

bool is_whitespace(char c) { return c == ' ' || c == '\t' || c == '\r' || c == '\n'; }

const char* skip_ws(const char* p, const char* end) {
    while (p < end && is_whitespace(*p)) ++p;
    return p;
}

bool parse_int(const char*& p, const char* end, int& value) {
    value = 0;
    bool found = false;
    while (p < end && *p >= '0' && *p <= '9') {
        value = value * 10 + (*p - '0');
        found = true;
        ++p;
    }
    return found;
}

int month_to_num(const std::string& mon) {
    if (mon == "Jan") return 1;
    if (mon == "Feb") return 2;
    if (mon == "Mar") return 3;
    if (mon == "Apr") return 4;
    if (mon == "May") return 5;
    if (mon == "Jun") return 6;
    if (mon == "Jul") return 7;
    if (mon == "Aug") return 8;
    if (mon == "Sep") return 9;
    if (mon == "Oct") return 10;
    if (mon == "Nov") return 11;
    if (mon == "Dec") return 12;
    return 0;
}

} // anonymous namespace

std::optional<mime_datetime> parse_date_header(const std::string& input) {
    const char* p = input.data();
    const char* end = p + input.size();

    p = skip_ws(p, end);
    if (p >= end) return std::nullopt;

    // Skip optional day-of-week (e.g., "Mon, ")
    if (p + 4 < end) {
        char dow[4] = {static_cast<char>(std::tolower(p[0])),
                       static_cast<char>(std::tolower(p[1])),
                       static_cast<char>(std::tolower(p[2]))};
        if (strncmp(dow, "mon", 3) == 0 || strncmp(dow, "tue", 3) == 0 ||
            strncmp(dow, "wed", 3) == 0 || strncmp(dow, "thu", 3) == 0 ||
            strncmp(dow, "fri", 3) == 0 || strncmp(dow, "sat", 3) == 0 ||
            strncmp(dow, "sun", 3) == 0) {
            p += 3;
            if (p < end && *p == ',') ++p;
            p = skip_ws(p, end);
        }
    }

    mime_datetime dt{};
    // Day
    if (!parse_int(p, end, dt.day) || dt.day < 1 || dt.day > 31) return std::nullopt;
    p = skip_ws(p, end);
    // Month abbreviation
    std::string month_str;
    while (p < end && std::isalpha(*p) && month_str.size() < 3) {
        month_str.push_back(static_cast<char>(std::tolower(*p)));
        ++p;
    }
    if (month_str.size() < 3) return std::nullopt;
    month_str[0] = static_cast<char>(std::toupper(month_str[0]));
    dt.month = month_to_num(month_str);
    if (dt.month == 0) return std::nullopt;
    p = skip_ws(p, end);
    // Year
    if (!parse_int(p, end, dt.year)) return std::nullopt;
    if (dt.year < 100) dt.year += 1900; // two-digit year
    p = skip_ws(p, end);
    // Hour
    if (!parse_int(p, end, dt.hour) || dt.hour > 23) return std::nullopt;
    if (p < end && *p == ':') ++p; else return std::nullopt;
    // Minute
    if (!parse_int(p, end, dt.minute) || dt.minute > 59) return std::nullopt;
    if (p < end && *p == ':') {
        ++p;
        if (!parse_int(p, end, dt.second) || dt.second > 59) return std::nullopt;
    } else {
        dt.second = 0;
    }
    p = skip_ws(p, end);

    // Timezone
    if (p < end && (*p == '+' || *p == '-')) {
        bool neg = (*p == '-');
        ++p;
        int tz_h = 0, tz_m = 0;
        if (!parse_int(p, end, tz_h) || tz_h > 23) return std::nullopt;
        if (p < end && *p == ':') ++p;
        if (p < end && *p >= '0' && *p <= '9') {
            if (!parse_int(p, end, tz_m) || tz_m > 59) return std::nullopt;
        }
        dt.tz_offset_minutes = (tz_h * 60 + tz_m) * (neg ? -1 : 1);
    } else {
        // Try to parse military zone or obs‑zone
        if (p < end && std::isalpha(*p)) {
            std::string zone;
            while (p < end && std::isalpha(*p)) zone.push_back(static_cast<char>(std::tolower(*p++)));
            if (zone == "ut" || zone == "gmt") dt.tz_offset_minutes = 0;
            else if (zone == "est") dt.tz_offset_minutes = -300;
            else if (zone == "edt") dt.tz_offset_minutes = -240;
            else if (zone == "cst") dt.tz_offset_minutes = -360;
            else if (zone == "cdt") dt.tz_offset_minutes = -300;
            else if (zone == "mst") dt.tz_offset_minutes = -420;
            else if (zone == "mdt") dt.tz_offset_minutes = -360;
            else if (zone == "pst") dt.tz_offset_minutes = -480;
            else if (zone == "pdt") dt.tz_offset_minutes = -420;
            else if (zone == "a") dt.tz_offset_minutes = -60;
            else if (zone == "b") dt.tz_offset_minutes = -120;
            else if (zone == "c") dt.tz_offset_minutes = -180;
            else if (zone == "d") dt.tz_offset_minutes = -240;
            else if (zone == "e") dt.tz_offset_minutes = -300;
            else if (zone == "f") dt.tz_offset_minutes = -360;
            else if (zone == "g") dt.tz_offset_minutes = -420;
            else if (zone == "h") dt.tz_offset_minutes = -480;
            else if (zone == "i") dt.tz_offset_minutes = -540;
            else if (zone == "k") dt.tz_offset_minutes = -600;
            else if (zone == "l") dt.tz_offset_minutes = -660;
            else if (zone == "m") dt.tz_offset_minutes = -720;
            else dt.tz_offset_minutes = 0; // unknown assumed UTC
        } else {
            dt.tz_offset_minutes = 0;
        }
    }

    return dt;
}

} // namespace mailguard