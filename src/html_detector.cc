// html_detector.cc – Scans HTML for dangerous elements
#include "mailguard/html_detector.h"
#include <algorithm>
#include <cctype>
#include <string>
#include <vector>
#include <set>

namespace mailguard {

namespace {

const std::set<std::string> dangerous_tags = {
    "script", "iframe", "object", "embed", "applet", "form", "input",
    "link", "meta", "base", "frame", "frameset", "style", "svg", "math"
};

const std::set<std::string> event_attributes = {
    "onclick", "ondblclick", "onmousedown", "onmouseup", "onmouseover",
    "onmousemove", "onmouseout", "onkeypress", "onkeydown", "onkeyup",
    "onload", "onunload", "onerror", "onscroll", "onresize", "onselect",
    "onchange", "onsubmit", "onreset", "onfocus", "onblur", "onabort"
};

const std::set<std::string> dangerous_attributes = {
    "srcdoc", "sandbox", "allow", "allowfullscreen", "allowpaymentrequest",
    "referrerpolicy", "loading", "importance", "autofocus"
};

std::string lower(std::string s) {
    std::transform(s.begin(), s.end(), s.begin(), ::tolower);
    return s;
}

void skip_whitespace(const std::string& s, size_t& pos) {
    while (pos < s.size() && (s[pos] == ' ' || s[pos] == '\t' || s[pos] == '\r' || s[pos] == '\n')) ++pos;
}

std::string read_tag_name(const std::string& s, size_t& pos) {
    std::string name;
    while (pos < s.size() && (std::isalnum(s[pos]) || s[pos] == '-' || s[pos] == ':')) {
        name.push_back(s[pos++]);
    }
    return name;
}

std::string read_attribute_name(const std::string& s, size_t& pos) {
    std::string name;
    while (pos < s.size() && (std::isalnum(s[pos]) || s[pos] == '-' || s[pos] == ':')) {
        name.push_back(s[pos++]);
    }
    return name;
}

void skip_attribute_value(const std::string& s, size_t& pos) {
    if (pos >= s.size()) return;
    if (s[pos] == '"' || s[pos] == '\'') {
        char quote = s[pos++];
        while (pos < s.size() && s[pos] != quote) {
            if (s[pos] == '\\') pos++;
            pos++;
        }
        if (pos < s.size()) pos++; // closing quote
    } else {
        while (pos < s.size() && s[pos] != ' ' && s[pos] != '\t' && s[pos] != '>' && s[pos] != '/') pos++;
    }
}

} // anonymous namespace

std::vector<html_finding> detect_html_risks(const std::string& html) {
    std::vector<html_finding> findings;
    size_t pos = 0;

    while (pos < html.size()) {
        // Find start of tag
        size_t tag_start = html.find('<', pos);
        if (tag_start == std::string::npos) break;
        pos = tag_start + 1;
        if (pos >= html.size()) break;

        // Skip comments and DOCTYPE
        if (html[pos] == '!') {
            if (pos + 3 < html.size() && html.substr(pos, 3) == "!--") {
                pos = html.find("-->", pos) + 3;
                continue;
            }
            if (pos + 7 < html.size() && lower(html.substr(pos, 7)) == "doctype") {
                pos = html.find('>', pos) + 1;
                continue;
            }
            pos = html.find('>', pos) + 1;
            continue;
        }

        // Read tag name
        size_t name_start = pos;
        std::string tag_name = read_tag_name(html, pos);
        std::string tag_lower = lower(tag_name);
        if (tag_lower.empty()) continue;

        // Check dangerous tag
        if (dangerous_tags.count(tag_lower)) {
            findings.push_back({tag_name, "", html_risk::HIGH});
        }

        // Read attributes
        while (pos < html.size() && html[pos] != '>' && html[pos] != '/') {
            skip_whitespace(html, pos);
            if (pos >= html.size() || html[pos] == '>' || html[pos] == '/') break;

            std::string attr_name = read_attribute_name(html, pos);
            std::string attr_lower = lower(attr_name);
            if (attr_name.empty()) break;

            skip_whitespace(html, pos);
            if (pos < html.size() && html[pos] == '=') {
                pos++; // '='
                skip_whitespace(html, pos);
                skip_attribute_value(html, pos);
            }

            // Check event handler
            if (event_attributes.count(attr_lower)) {
                findings.push_back({tag_name, attr_name, html_risk::MEDIUM});
            }
            if (dangerous_attributes.count(attr_lower)) {
                findings.push_back({tag_name, attr_name, html_risk::MEDIUM});
            }

            // Check href with javascript:
            if (attr_lower == "href" && pos > 0) {
                // We already skipped value; can't easily backtrack.
                // In a production system, we'd capture the value. For now, we flag all href for review.
                findings.push_back({tag_name, attr_name, html_risk::LOW});
            }
        }

        // Move past '>' or '/>'
        if (pos < html.size() && html[pos] == '/') pos++;
        if (pos < html.size() && html[pos] == '>') pos++;
    }

    return findings;
}

} // namespace mailguard