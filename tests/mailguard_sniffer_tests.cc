#include "mailguard/mime_sniffer.h"
#include <cassert>
#include <iostream>
#include <string>
#include <vector>

using namespace mailguard;

void test_sniff_jpeg() {
    uint8_t jpg[] = {0xFF, 0xD8, 0xFF, 0xE0, 0x00, 0x10, 'J', 'F', 'I', 'F'};
    sniff_result r = sniff_mime(jpg, 10, "photo.jpg", "image/jpeg");
    assert(r.mime_type == "image/jpeg");
    assert(r.confidence >= 90);
}

void test_sniff_magic_overrides_extension() {
    uint8_t png[] = {0x89, 'P', 'N', 'G', '\r', '\n', 0x1A, '\n'};
    sniff_result r = sniff_mime(png, 8, "virus.exe", "application/octet-stream");
    assert(r.mime_type == "image/png");
}

void test_sniff_extension_only() {
    uint8_t data[] = "plain text";
    sniff_result r = sniff_mime(data, 10, "document.pdf", "");
    assert(r.mime_type == "application/pdf");
    assert(r.source == sniff_source::EXTENSION);
}

void test_sniff_unknown() {
    sniff_result r = sniff_mime(nullptr, 0, "", "");
    assert(r.mime_type == "application/octet-stream");
    assert(r.confidence == 0);
}

void test_safe_mime_type_jpeg() {
    uint8_t jpg[] = {0xFF, 0xD8, 0xFF, 0xE0};
    assert(safe_mime_type(jpg, 4, "picture.jpg") == "image/jpeg");
}

void test_safe_mime_type_unknown() {
    assert(safe_mime_type(nullptr, 0, "unknown.xyz") == "application/octet-stream");
}

int main() {
    test_sniff_jpeg();
    test_sniff_magic_overrides_extension();
    test_sniff_extension_only();
    test_sniff_unknown();
    test_safe_mime_type_jpeg();
    test_safe_mime_type_unknown();
    std::cout << "All MIME sniffer tests passed.\n";
    return 0;
}
