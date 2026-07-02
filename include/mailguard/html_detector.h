// html_detector.h – Detects dangerous HTML in email bodies
#ifndef MAILGUARD_HTML_DETECTOR_H
#define MAILGUARD_HTML_DETECTOR_H

#include <string>
#include <vector>

namespace mailguard {

enum class html_risk { NONE, LOW, MEDIUM, HIGH };

struct html_finding {
    std::string tag;
    std::string attribute;
    html_risk risk;
};

std::vector<html_finding> detect_html_risks(const std::string& html);

} // namespace mailguard

#endif