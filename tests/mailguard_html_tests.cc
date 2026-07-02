// mailguard_html_tests.cc – HTML risk detection tests
#include "mailguard/html_detector.h"
#include <cassert>
#include <iostream>
#include <string>

using namespace mailguard;

void test_script_tag() {
    auto findings = detect_html_risks("<html><body><script>alert(1)</script></body></html>");
    assert(!findings.empty());
    bool has_script = false;
    for (auto& f : findings) if (f.tag == "script") has_script = true;
    assert(has_script);
}

void test_iframe_tag() {
    auto findings = detect_html_risks("<iframe src=\"evil.com\"></iframe>");
    assert(!findings.empty());
    bool has_iframe = false;
    for (auto& f : findings) if (f.tag == "iframe") has_iframe = true;
    assert(has_iframe);
}

void test_event_handler() {
    auto findings = detect_html_risks("<div onclick=\"doSomething()\">Click</div>");
    bool has_onclick = false;
    for (auto& f : findings) if (f.attribute == "onclick") has_onclick = true;
    assert(has_onclick);
}

void test_benign_html() {
    auto findings = detect_html_risks("<html><body><p>Hello</p></body></html>");
    assert(findings.empty());
}

void test_empty_input() {
    auto findings = detect_html_risks("");
    assert(findings.empty());
}

int main() {
    test_script_tag();
    test_iframe_tag();
    test_event_handler();
    test_benign_html();
    test_empty_input();
    std::cout << "All HTML tests passed.\n";
    return 0;
}