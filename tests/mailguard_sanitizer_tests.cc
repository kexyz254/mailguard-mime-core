#include "mailguard/html_sanitizer.h"
#include <cassert>
#include <iostream>
#include <string>
using namespace mailguard;

void test_allow_basic() {
    std::string html = "<p>Hello</p>";
    assert(sanitize_html(html) == html);
}

void test_strip_script() {
    std::string html = "<script>evil</script><p>ok</p>";
    std::string sane = sanitize_html(html);
    assert(sane.find("<script>") == std::string::npos);
    assert(sane.find("<p>") != std::string::npos);
}

void test_strip_event_handler() {
    std::string html = "<p onclick='x'>Text</p>";
    std::string sane = sanitize_html(html);
    assert(sane.find("onclick") == std::string::npos);
}

void test_keep_href() {
    std::string html = "<a href=\"http://example.com\">Link</a>";
    std::string sane = sanitize_html(html);
    assert(sane.find("href=") != std::string::npos);
}

void test_strip_unknown_tag() {
    sanitizer_config cfg;
    cfg.allowed_tags = {"p"};
    std::string html = "<div>Div</div><p>Para</p>";
    std::string sane = sanitize_html(html, cfg);
    assert(sane.find("<div>") == std::string::npos);
    assert(sane.find("<p>") != std::string::npos);
}

int main() {
    test_allow_basic();
    test_strip_script();
    test_strip_event_handler();
    test_keep_href();
    test_strip_unknown_tag();
    std::cout << "All sanitizer tests passed.\n";
    return 0;
}