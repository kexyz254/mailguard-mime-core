// mime_date_parser.h - MailGuard MIME Core
// Parses RFC 5322 date-time strings (Date header).

#ifndef MAILGUARD_MIME_DATE_PARSER_H
#define MAILGUARD_MIME_DATE_PARSER_H

#include <cstdint>
#include <string>
#include <optional>
#include <ctime>

namespace mailguard {

struct mime_datetime {
    int year;
    int month;   // 1-12
    int day;     // 1-31
    int hour;
    int minute;
    int second;
    int tz_offset_minutes; // offset from UTC in minutes
};

std::optional<mime_datetime> parse_date_header(const std::string& input);

} // namespace mailguard

#endif // MAILGUARD_MIME_DATE_PARSER_H