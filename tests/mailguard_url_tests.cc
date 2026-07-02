// mailguard_url_tests.cc – URL extraction tests
#include "mailguard/url_extractor.h"
#include <cassert>
#include <iostream>
#include <string>

using namespace mailguard;

void test_http_url() {
    auto urls = extract_urls("Visit http://example.com now");
    assert(urls.size() == 1);
    assert(urls[0] == "http://example.com");
}

void test_https_url() {
    auto urls = extract_urls("Secure https://secure.example.com/path?q=1");
    assert(urls.size() == 1);
    assert(urls[0].find("https://") == 0);
}

void test_ftp_url() {
    auto urls = extract_urls("Download ftp://files.example.com/archive.zip");
    assert(urls.size() == 1);
    assert(urls[0].find("ftp://") == 0);
}

void test_mailto_url() {
    auto urls = extract_urls("Email mailto:user@example.com for info");
    assert(urls.size() == 1);
    assert(urls[0] == "mailto:user@example.com");
}

void test_multiple_urls() {
    auto urls = extract_urls("A http://a.com B http://b.com");
    assert(urls.size() == 2);
}

void test_percent_encoding() {
    auto urls = extract_urls("http://example.com/path%20with%20spaces");
    assert(urls.size() == 1);
    assert(urls[0].find("%20") == std::string::npos); // should be decoded
}

void test_no_url() {
    auto urls = extract_urls("Plain text without URL");
    assert(urls.empty());
}

void test_url_in_angle_brackets() {
    auto urls = extract_urls("<http://example.com>");
    assert(urls.size() == 1);
    // The bracket is not included
    assert(urls[0].find('<') == std::string::npos);
}

void test_url_with_port() {
    auto urls = extract_urls("http://example.com:8080/path");
    assert(urls.size() == 1);
    assert(urls[0].find(":8080") != std::string::npos);
}

void test_empty_input() {
    auto urls = extract_urls("");
    assert(urls.empty());
}

void test_long_url() {
    std::string long_path(500, 'a');
    auto urls = extract_urls("http://example.com/" + long_path);
    assert(urls.size() == 1);
}

int main() {
    test_http_url();
    test_https_url();
    test_ftp_url();
    test_mailto_url();
    test_multiple_urls();
    test_percent_encoding();
    test_no_url();
    test_url_in_angle_brackets();
    test_url_with_port();
    test_empty_input();
    test_long_url();
    std::cout << "All URL tests passed.\n";
    return 0;
}