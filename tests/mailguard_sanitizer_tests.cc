#include "mailguard/html_sanitizer.h"
#include <cassert>
#include <iostream>
#include <string>
using namespace mailguard;

void test_allow_basic() {
    assert(sanitize_html("<p>Hello</p>") == "<p>Hello</p>");
}
void test_strip_script() {
    auto s = sanitize_html("<script>evil</script><p>ok</p>");
    assert(s.find("<script>") == std::string::npos && s.find("<p>") != std::string::npos);
}
void test_strip_onclick() {
    auto s = sanitize_html("<p onclick='x'>Text</p>");
    assert(s.find("onclick") == std::string::npos);
}
void test_keep_href() {
    auto s = sanitize_html("<a href=\"http://a.com\">Link</a>");
    assert(s.find("href=") != std::string::npos);
}
void test_strip_unknown_tag() {
    sanitizer_config cfg;
    cfg.allowed_tags = {"p"};
    auto s = sanitize_html("<div>X</div><p>Y</p>", cfg);
    assert(s.find("<div>") == std::string::npos && s.find("<p>") != std::string::npos);
}
int main() {
    test_allow_basic();
    test_strip_script();
    test_strip_onclick();
    test_keep_href();
    test_strip_unknown_tag();
    std::cout << "All sanitizer tests passed.\n";
    return 0;
}