// mailguard_date_tests.cc – Exhaustive date parsing tests
#include "mailguard/mime_date_parser.h"
#include <cassert>
#include <iostream>
#include <string>

using namespace mailguard;

void test_rfc5322_example() {
    auto dt = parse_date_header("Thu, 01 Jan 2025 12:00:00 +0000");
    assert(dt.has_value());
    assert(dt->day == 1);
    assert(dt->month == 1);
    assert(dt->year == 2025);
    assert(dt->hour == 12);
    assert(dt->minute == 0);
    assert(dt->tz_offset_minutes == 0);
}

void test_obs_zone_names() {
    auto dt1 = parse_date_header("01 Jan 2025 12:00:00 EST");
    assert(dt1.has_value());
    assert(dt1->tz_offset_minutes == -300);

    auto dt2 = parse_date_header("01 Jan 2025 12:00:00 PST");
    assert(dt2.has_value());
    assert(dt2->tz_offset_minutes == -480);

    auto dt3 = parse_date_header("01 Jan 2025 12:00:00 GMT");
    assert(dt3.has_value());
    assert(dt3->tz_offset_minutes == 0);
}

void test_two_digit_year() {
    auto dt = parse_date_header("01 Jan 98 00:00:00 +0000");
    assert(dt.has_value());
    assert(dt->year == 1998);
}

void test_no_seconds() {
    auto dt = parse_date_header("01 Jan 2025 12:00 +0000");
    assert(dt.has_value());
    assert(dt->second == 0);
}

void test_negative_offset() {
    auto dt = parse_date_header("01 Jan 2025 00:00:00 -0500");
    assert(dt.has_value());
    assert(dt->tz_offset_minutes == -300);
}

void test_offset_with_colon() {
    auto dt = parse_date_header("01 Jan 2025 12:00:00 +05:30");
    assert(dt.has_value());
    assert(dt->tz_offset_minutes == 330);
}

void test_day_name_case_insensitive() {
    auto dt = parse_date_header("thu, 01 Jan 2025 12:00:00 +0000");
    assert(dt.has_value());
    auto dt2 = parse_date_header("THU, 01 Jan 2025 12:00:00 +0000");
    assert(dt2.has_value());
}

void test_missing_day_name() {
    auto dt = parse_date_header("01 Jan 2025 12:00:00 +0000");
    assert(dt.has_value());
}

void test_malformed_input() {
    auto dt = parse_date_header("not a date");
    assert(!dt.has_value());
}

void test_empty_input() {
    auto dt = parse_date_header("");
    assert(!dt.has_value());
}

void test_leap_year() {
    auto dt = parse_date_header("29 Feb 2024 12:00:00 +0000");
    assert(dt.has_value());
    assert(dt->day == 29);
    assert(dt->month == 2);
    assert(dt->year == 2024);
}

void test_military_zones() {
    // A = -1, Z = -12
    auto dt = parse_date_header("01 Jan 2025 12:00:00 A");
    assert(dt.has_value());
    assert(dt->tz_offset_minutes == -60);
    auto dt2 = parse_date_header("01 Jan 2025 12:00:00 M");
    assert(dt2.has_value());
    assert(dt2->tz_offset_minutes == -720);
}

int main() {
    test_rfc5322_example();
    test_obs_zone_names();
    test_two_digit_year();
    test_no_seconds();
    test_negative_offset();
    test_offset_with_colon();
    test_day_name_case_insensitive();
    test_missing_day_name();
    test_malformed_input();
    test_empty_input();
    test_leap_year();
    test_military_zones();
    std::cout << "All date tests passed.\n";
    return 0;
}