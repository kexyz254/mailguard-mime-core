
// mailguard_multipart_tests.cc - Tests for multipart_parser and mime_boundary

#include "mailguard/multipart_parser.h"
#include "mailguard/mime_boundary.h"
#include <cassert>
#include <cstring>
#include <iostream>
#include <string>

using namespace mailguard;

void test_boundary_match() {
    mime_boundary b("abc");
    byte_view line(reinterpret_cast<const uint8_t*>("--abc"), 5);
    assert(b.is_boundary(line));
    assert(!b.is_closing_boundary(line));
}

void test_closing_boundary() {
    mime_boundary b("abc");
    byte_view line(reinterpret_cast<const uint8_t*>("--abc--"), 7);
    assert(b.is_closing_boundary(line));
}

void test_simple_multipart() {
    std::string body = 
        "preamble\r\n"
        "--myboundary\r\n"
        "Content-Type: text/plain\r\n"
        "\r\n"
        "Hello\r\n"
        "--myboundary\r\n"
        "Content-Type: text/html\r\n"
        "\r\n"
        "<html></html>\r\n"
        "--myboundary--\r\n";

    byte_view input(reinterpret_cast<const uint8_t*>(body.data()), body.size());
    mime_part part = parse_multipart_body("myboundary", input);
    assert(part.is_multipart);
    assert(part.sub_parts.size() == 2);
    // Check first part body
    assert(part.sub_parts[0]->body.size() > 0);
    std::string s1(part.sub_parts[0]->body.begin(), part.sub_parts[0]->body.end());
    assert(s1.find("Hello") != std::string::npos);
}

void test_empty_multipart() {
    std::string body = "--myboundary--";
    byte_view input(reinterpret_cast<const uint8_t*>(body.data()), body.size());
    mime_part part = parse_multipart_body("myboundary", input);
    assert(part.is_multipart);
    assert(part.sub_parts.empty());
}

int main() {
    test_boundary_match();
    test_closing_boundary();
    test_simple_multipart();
    test_empty_multipart();
    std::cout << "All multipart tests passed.\n";
    return 0;
}