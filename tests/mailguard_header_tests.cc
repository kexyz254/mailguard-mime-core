// mailguard_header_tests.cc - Unit tests for rfc822_header and header_params

#include "mailguard/rfc822_header.h"
#include "mailguard/header_params.h"
#include <cassert>
#include <cstring>
#include <iostream>
#include <string>

using namespace mailguard;

void test_basic_header() {
    byte_view input(reinterpret_cast<const uint8_t*>("Content-Type: text/html\r\n"), 25);
    auto h = rfc822_header::parse(input);
    assert(h.has_value());
    assert(h->name == "content-type");
    assert(h->body == "text/html");
}

void test_unfolding_header() {
    const char* raw = "Received: from server.example.com\r\n by localhost\r\n\twith SMTP id 12345\r\n";
    byte_view input(reinterpret_cast<const uint8_t*>(raw), strlen(raw));
    auto h = rfc822_header::parse(input);
    assert(h.has_value());
    assert(h->name == "received");
    assert(h->body.find("from server.example.com") != std::string::npos);
    assert(h->body.find("by localhost") != std::string::npos);
    assert(h->body.find("with SMTP id 12345") != std::string::npos);
}

void test_invalid_header_no_colon() {
    byte_view input(reinterpret_cast<const uint8_t*>("NoColon\r\n"), 8);
    auto h = rfc822_header::parse(input);
    assert(!h.has_value());
}

void test_empty_input() {
    byte_view input(nullptr, 0);
    auto h = rfc822_header::parse(input);
    assert(!h.has_value());
}

void test_header_with_leading_space() {
    byte_view input(reinterpret_cast<const uint8_t*>(" Subject: test\r\n"), 15);
    auto h = rfc822_header::parse(input);
    assert(!h.has_value()); // leading space invalidates header name
}

void test_header_with_encoded_words() {
    const char* raw = "Subject: =?UTF-8?Q?Hello=20World?=\r\n";
    byte_view input(reinterpret_cast<const uint8_t*>(raw), strlen(raw));
    auto h = rfc822_header::parse(input);
    assert(h.has_value());
    // The body should have the decoded text "Hello World"
    assert(h->body.find("Hello World") != std::string::npos);
}

void test_header_params_basic() {
    std::string body = "text/html; charset=utf-8; boundary=--abc";
    auto params = parse_header_params(body);
    assert(params.size() == 2);
    assert(params[0].first == "charset" && params[0].second == "utf-8");
    assert(params[1].first == "boundary" && params[1].second == "--abc");
}

void test_header_params_quoted() {
    std::string body = "attachment; filename=\"hello world.pdf\"";
    auto params = parse_header_params(body);
    assert(params.size() == 1);
    assert(params[0].first == "filename" && params[0].second == "hello world.pdf");
}

void test_header_params_escaped_quote() {
    std::string body = "name=\"a\\\"quote\"; value=simple";
    auto params = parse_header_params(body);
    assert(params.size() == 2);
    assert(params[0].second == "a\"quote");
    assert(params[1].second == "simple");
}

void test_header_params_empty_body() {
    std::string body = "";
    auto params = parse_header_params(body);
    assert(params.empty());
}

void test_header_params_only_semicolons() {
    std::string body = ";;;";
    auto params = parse_header_params(body);
    assert(params.empty());
}

void test_header_params_value_with_semicolon() {
    std::string body = "key=\"val;ue\"; next=ok";
    auto params = parse_header_params(body);
    assert(params.size() == 2);
    assert(params[0].second == "val;ue");
    assert(params[1].second == "ok");
}

int main() {
    test_basic_header();
    test_unfolding_header();
    test_invalid_header_no_colon();
    test_empty_input();
    test_header_with_leading_space();
    test_header_with_encoded_words();
    test_header_params_basic();
    test_header_params_quoted();
    test_header_params_escaped_quote();
    test_header_params_empty_body();
    test_header_params_only_semicolons();
    test_header_params_value_with_semicolon();
    std::cout << "All header/params tests passed.\n";
    return 0;
}