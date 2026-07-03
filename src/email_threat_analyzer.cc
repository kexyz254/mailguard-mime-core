// email_threat_analyzer.cc – Threat analysis engine
#include "mailguard/email_threat_analyzer.h"
#include "mailguard/attachment_index.h"
#include "mailguard/url_extractor.h"
#include "mailguard/html_detector.h"
#include "mailguard/charset_converter.h"
#include "mailguard/magic_byte_detector.h"
#include <algorithm>
#include <sstream>
namespace mailguard {
static int clamp(int v, int lo, int hi) { return std::max(lo, std::min(hi, v)); }
threat_score analyze_email_threat(const parsed_message& msg,
                                  const std::string& spf_record,
                                  const std::vector<dkim_signature>& dkim_sigs,
                                  const std::string& dmarc_record,
                                  const std::vector<std::string>& received_headers) {
    threat_score ts{};
    // Authentication check
    std::string from_domain;
    for (const auto& h : msg.headers)
        if (h.name == "from") { size_t at = h.body.find('@'); if (at != std::string::npos) from_domain = h.body.substr(at+1); break; }
    auto auth = evaluate_auth(spf_record, dkim_sigs, dmarc_record, from_domain);
    if (!auth.spf_pass) { ts.score += 15; ts.findings.push_back("SPF failed"); }
    if (!auth.dkim_pass) { ts.score += 15; ts.findings.push_back("DKIM failed or missing"); }
    if (auth.disposition == "reject") { ts.score += 30; ts.findings.push_back("DMARC policy is reject"); }
    else if (auth.disposition == "quarantine") { ts.score += 15; ts.findings.push_back("DMARC policy quarantine"); }
    // Attachment scanning
    auto attachments = index_attachments(msg);
    for (const auto& att : attachments) {
        if (att.size > 10*1024*1024) { ts.score += 20; ts.findings.push_back("Large attachment: "+att.filename); }
        if (att.mime_type == "application/x-msdownload") { ts.score += 30; ts.findings.push_back("Executable attachment: "+att.filename); }
        // Check magic bytes for mismatch
        std::string magic = detect_mime_by_magic(att.body.empty() ? nullptr : att.body.data(), att.body.size());
        if (magic != "application/octet-stream" && magic != att.mime_type) {
            ts.score += 25; ts.findings.push_back("MIME type mismatch: " + att.filename + " claims " + att.mime_type + " but is " + magic);
        }
    }
    // URL scanning
    std::string body_text(reinterpret_cast<const char*>(msg.root_part.body.data()), msg.root_part.body.size());
    auto urls = extract_urls(body_text);
    for (const auto& url : urls) {
        if (url.find("http://") == 0) { ts.score += 10; ts.findings.push_back("Plain HTTP URL: "+url); }
        if (url.find("bit.ly") != std::string::npos || url.find("tinyurl") != std::string::npos)
            { ts.score += 15; ts.findings.push_back("URL shortener: "+url); }
    }
    // HTML risks
    auto findings = detect_html_risks(body_text);
    if (!findings.empty()) { ts.score += 20; ts.findings.push_back("Dangerous HTML elements detected"); }
    // Received chain analysis
    auto hops = analyze_received_chain(received_headers);
    for (const auto& hop : hops)
        if (hop.is_suspicious) { ts.score += 10; ts.findings.push_back("Suspicious hop: "+hop.reason); }
    ts.score = clamp(ts.score, 0, 100);
    if (ts.score >= 50) ts.is_malicious = true;
    else if (ts.score >= 30) ts.is_malicious = true; // cautious
    else ts.is_malicious = false;
    if (ts.score >= 80) ts.recommendation = "Reject message immediately";
    else if (ts.score >= 50) ts.recommendation = "Quarantine for review";
    else if (ts.score >= 30) ts.recommendation = "Flag with warning";
    else ts.recommendation = "Deliver normally";
    return ts;
}
}
