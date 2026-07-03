#include "mailguard/magic_byte_detector.h"
#include <cassert>
#include <iostream>
#include <string>

using namespace mailguard;

void test_jpeg() {
    uint8_t jpg[] = {0xFF, 0xD8, 0xFF, 0xE0, 0x00, 0x10, 'J', 'F', 'I', 'F'};
    assert(detect_mime_by_magic(jpg, 10) == "image/jpeg");
}

void test_png() {
    uint8_t png[] = {0x89, 'P', 'N', 'G', '\r', '\n', 0x1A, '\n'};
    assert(detect_mime_by_magic(png, 8) == "image/png");
}

void test_gif() {
    uint8_t gif[] = {'G', 'I', 'F', '8', '7', 'a'};
    assert(detect_mime_by_magic(gif, 6) == "image/gif");
}

void test_pdf() {
    uint8_t pdf[] = {'%', 'P', 'D', 'F', '-', '1', '.', '4'};
    assert(detect_mime_by_magic(pdf, 8) == "application/pdf");
}

void test_zip() {
    uint8_t zip[] = {'P', 'K', 0x03, 0x04, 0x14, 0x00, 0x00, 0x00};
    assert(detect_mime_by_magic(zip, 8) == "application/zip");
}

void test_unknown() {
    uint8_t unknown[] = {0x00, 0x00, 0x00, 0x00};
    assert(detect_mime_by_magic(unknown, 4) == "application/octet-stream");
}

void test_empty() {
    assert(detect_mime_by_magic(nullptr, 0) == "application/octet-stream");
}

int main() {
    test_jpeg();
    test_png();
    test_gif();
    test_pdf();
    test_zip();
    test_unknown();
    test_empty();
    std::cout << "All magic byte tests passed.\n";
    return 0;
}
