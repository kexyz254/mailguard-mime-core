// html_sanitizer.cc – HTML sanitizer for email bodies
#include "mailguard/html_sanitizer.h"
#include <cctype>
#include <algorithm>
#include <set>

namespace mailguard {

namespace {
void skip_ws(const std::string& s, size_t& pos) {
    while (pos < s.size() && (s[pos] == ' ' || s[pos] == '\t' || s[pos] == '\r' || s[pos] == '\n')) ++pos;
}
std::string lower(const std::string& s) {
    std::string r = s;
    for (char& c : r) c = static_cast<char>(std::tolower(c));
    return r;
}
}

std::string sanitize_html(const std::string& html, const sanitizer_config& config) {
    sanitizer_config cfg = config;
    // Default allowed tags if not set
    if (cfg.allowed_tags.empty()) {
        cfg.allowed_tags = {"p","br","b","i","u","em","strong","a","img","div","span",
                            "table","tr","td","th","thead","tbody","ul","ol","li",
                            "h1","h2","h3","h4","h5","h6","hr","blockquote","pre","code","sub","sup"};
    }
    if (cfg.allowed_attributes.empty()) {
        cfg.allowed_attributes = {"href","src","alt","title","width","height","style","class","id","target","rel"};
    }

    std::string out;
    size_t pos = 0;
    while (pos < html.size()) {
        // Copy text until we hit '<'
        size_t tag_start = html.find('<', pos);
        if (tag_start == std::string::npos) {
            out += html.substr(pos);
            break;
        }
        out += html.substr(pos, tag_start - pos);
        pos = tag_start;
        // We're at '<'
        if (pos + 1 < html.size() && html[pos+1] == '/') {
            // Closing tag
            size_t end = html.find('>', pos);
            if (end == std::string::npos) { out += '<'; ++pos; continue; }
            std::string tag = html.substr(pos + 2, end - pos - 2);
            size_t space = tag.find(' ');
            if (space != std::string::npos) tag = tag.substr(0, space);
            std::string tag_lower = lower(tag);
            if (cfg.allowed_tags.count(tag_lower)) {
                out += html.substr(pos, end - pos + 1);
            }
            pos = end + 1;
        } else {
            // Opening or self-closing tag
            size_t end = html.find('>', pos);
            if (end == std::string::npos) { out += '<'; ++pos; continue; }
            std::string tag_section = html.substr(pos + 1, end - pos - 1);
            size_t space = tag_section.find(' ');
            std::string tag_name = (space == std::string::npos) ? tag_section : tag_section.substr(0, space);
            if (!tag_name.empty() && tag_name.back() == '/') tag_name.pop_back();
            std::string tag_lower = lower(tag_name);
            if (!cfg.allowed_tags.count(tag_lower)) {
                pos = end + 1;
                continue;
            }
            // Rebuild tag with only allowed attributes
            std::string rebuilt = "<" + tag_name;
            if (space != std::string::npos) {
                std::string attrs = tag_section.substr(space + 1);
                size_t ap = 0;
                while (ap < attrs.size()) {
                    skip_ws(attrs, ap);
                    if (ap >= attrs.size()) break;
                    size_t name_start = ap;
                    while (ap < attrs.size() && attrs[ap] != '=' && attrs[ap] != ' ' && attrs[ap] != '\t' && attrs[ap] != '>') ++ap;
                    std::string attr_name = attrs.substr(name_start, ap - name_start);
                    std::string attr_lower = lower(attr_name);
                    skip_ws(attrs, ap);
                    std::string attr_value;
                    if (ap < attrs.size() && attrs[ap] == '=') {
                        ++ap;
                        skip_ws(attrs, ap);
                        if (ap < attrs.size() && (attrs[ap] == '"' || attrs[ap] == '\'')) {
                            char quote = attrs[ap++];
                            while (ap < attrs.size() && attrs[ap] != quote) {
                                if (attrs[ap] == '\\') attr_value.push_back(attrs[ap++]);
                                attr_value.push_back(attrs[ap++]);
                            }
                            if (ap < attrs.size()) ++ap; // closing quote
                        } else {
                            while (ap < attrs.size() && attrs[ap] != ' ' && attrs[ap] != '\t' && attrs[ap] != '>') {
                                attr_value.push_back(attrs[ap++]);
                            }
                        }
                    }
                    if (cfg.allowed_attributes.count(attr_lower) || attr_lower.find("data-") == 0) {
                        rebuilt += " " + attr_name + "=\"" + attr_value + "\"";
                    }
                }
            }
            rebuilt += ">";
            out += rebuilt;
            pos = end + 1;
        }
    }
    return out;
}

} // namespace mailguard