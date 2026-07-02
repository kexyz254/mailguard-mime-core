// mailguard_smtp_tests.cc – SMTP conversation parser tests
#include "mailguard/smtp_conversation_parser.h"
#include <cassert>
#include <iostream>
#include <string>

using namespace mailguard;

void test_helo_and_quit() {
    std::string session = "HELO example.com\r\n250 Hello\r\nQUIT\r\n221 Bye\r\n";
    auto conv = parse_smtp_conversation(reinterpret_cast<const uint8_t*>(session.data()), session.size());
    assert(conv.lines.size() == 4);
    assert(conv.lines[0].command == smtp_command::HELO);
    assert(conv.lines[1].is_server && conv.lines[1].code == 250);
    assert(conv.lines[2].command == smtp_command::QUIT);
}

void test_simple_transaction() {
    std::string session = 
        "EHLO sender\r\n250 OK\r\n"
        "MAIL FROM:<a@b.com>\r\n250 OK\r\n"
        "RCPT TO:<c@d.com>\r\n250 OK\r\n"
        "DATA\r\n354 Start\r\n"
        "From: a@b.com\r\n\r\nHello\r\n.\r\n"
        "250 Queued\r\n"
        "QUIT\r\n221 Bye\r\n";
    auto conv = parse_smtp_conversation(reinterpret_cast<const uint8_t*>(session.data()), session.size());
    assert(conv.transactions.size() >= 1);
    assert(conv.transactions[0].mail_from == "a@b.com");
    assert(conv.transactions[0].rcpt_to.size() == 1);
    assert(conv.transactions[0].rcpt_to[0] == "c@d.com");
    assert(!conv.transactions[0].raw_data.empty());
}

void test_multiple_transactions() {
    std::string session = 
        "MAIL FROM:<x@y.com>\r\n250 OK\r\nRCPT TO:<z@w.com>\r\n250 OK\r\nDATA\r\n354\r\nbody1\r\n.\r\n250 OK\r\n"
        "MAIL FROM:<p@q.com>\r\n250 OK\r\nRCPT TO:<r@s.com>\r\n250 OK\r\nDATA\r\n354\r\nbody2\r\n.\r\n250 OK\r\n";
    auto conv = parse_smtp_conversation(reinterpret_cast<const uint8_t*>(session.data()), session.size());
    assert(conv.transactions.size() == 2);
}

void test_empty_input() {
    auto conv = parse_smtp_conversation(nullptr, 0);
    assert(conv.lines.empty());
    assert(conv.transactions.empty());
}

int main() {
    test_helo_and_quit();
    test_simple_transaction();
    test_multiple_transactions();
    test_empty_input();
    std::cout << "All SMTP tests passed.\n";
    return 0;
}