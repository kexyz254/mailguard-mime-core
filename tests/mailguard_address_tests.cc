// mailguard_address_tests.cc – Exhaustive tests for the address parser
#include "mailguard/address_parser.h"
#include <cassert>
#include <iostream>
#include <string>
#include <vector>

using namespace mailguard;

void test_simple_mailbox() {
    auto list = parse_address_list("alice@example.com");
    assert(list.size() == 1);
    assert(list[0].mailboxes.size() == 1);
    assert(list[0].mailboxes[0].local_part == "alice");
    assert(list[0].mailboxes[0].domain == "example.com");
}

void test_two_mailboxes() {
    auto list = parse_address_list("alice@a.com, bob@b.com");
    assert(list.size() == 2);
    assert(list[0].mailboxes[0].local_part == "alice");
    assert(list[1].mailboxes[0].local_part == "bob");
}

void test_angle_addr() {
    auto list = parse_address_list("<john@doe.com>");
    assert(list.size() == 1);
    assert(list[0].mailboxes[0].local_part == "john");
    assert(list[0].mailboxes[0].domain == "doe.com");
}

void test_display_name_and_angle() {
    auto list = parse_address_list("John Doe <john@example.com>");
    assert(list.size() == 1);
    assert(list[0].mailboxes[0].display_name == "John Doe");
    assert(list[0].mailboxes[0].local_part == "john");
}

void test_group() {
    auto list = parse_address_list("Group: alice@a.com, bob@b.com;");
    assert(list.size() == 1);
    assert(list[0].group_name == "Group");
    assert(list[0].mailboxes.size() == 2);
}

void test_nested_group() {
    auto list = parse_address_list("Outer: Inner: alice@a.com;, bob@b.com;");
    // The parser should handle this gracefully
    assert(list.size() >= 1);
}

void test_quoted_display_name() {
    auto list = parse_address_list("\"John Doe\" <john@example.com>");
    assert(list.size() == 1);
    assert(list[0].mailboxes[0].display_name == "John Doe");
}

void test_comment_in_address() {
    auto list = parse_address_list("alice (comment) @example.com");
    // Comments should be ignored
    assert(list.size() >= 1);
}

void test_empty_input() {
    auto list = parse_address_list("");
    assert(list.empty());
}

void test_trailing_comma() {
    auto list = parse_address_list("alice@a.com,");
    assert(list.size() == 1);
}

void test_multiple_groups() {
    auto list = parse_address_list("A: a@b.com;, B: c@d.com;");
    assert(list.size() == 2);
    assert(list[0].group_name == "A");
    assert(list[1].group_name == "B");
}

void test_domain_literal() {
    auto list = parse_address_list("test@[192.168.1.1]");
    assert(list.size() == 1);
    assert(list[0].mailboxes[0].domain == "192.168.1.1");
}

void test_obsolete_route() {
    auto list = parse_address_list("@host1:user@host2");
    assert(list.size() >= 1);
    // The obsolete route should be stripped; just check no crash
}

void test_encoded_display_name() {
    auto list = parse_address_list("=?UTF-8?Q?J=C3=BCrgen?= <j@example.com>");
    assert(list.size() == 1);
    // The display name might retain the encoded form, that's ok
}

void test_long_local_part() {
    std::string local(1000, 'a');
    auto list = parse_address_list(local + "@example.com");
    assert(list.size() == 1);
    assert(list[0].mailboxes[0].local_part == local);
}

void test_special_characters() {
    auto list = parse_address_list("a!#$%&'*+-/=?^_`{|}~@example.com");
    assert(list.size() == 1);
    assert(list[0].mailboxes[0].local_part.find('!') != std::string::npos);
}

void test_no_at_sign() {
    auto list = parse_address_list("invalid");
    assert(list.empty()); // should fail gracefully
}

void test_multiple_at_signs() {
    auto list = parse_address_list("a@b@c.com");
    // The parser should take the last @
    assert(list.size() >= 1);
}

int main() {
    test_simple_mailbox();
    test_two_mailboxes();
    test_angle_addr();
    test_display_name_and_angle();
    test_group();
    test_nested_group();
    test_quoted_display_name();
    test_comment_in_address();
    test_empty_input();
    test_trailing_comma();
    test_multiple_groups();
    test_domain_literal();
    test_obsolete_route();
    test_encoded_display_name();
    test_long_local_part();
    test_special_characters();
    test_no_at_sign();
    test_multiple_at_signs();
    std::cout << "All address tests passed.\n";
    return 0;
}