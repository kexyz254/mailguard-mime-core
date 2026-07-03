#include "mailguard/email_threat_analyzer.h"
#include <cassert>
#include <iostream>
int main() {
    mailguard::parsed_message msg;
    std::string spf = "v=spf1 -all";
    std::vector<mailguard::dkim_signature> dkim;
    std::string dmarc = "v=DMARC1; p=reject";
    std::vector<std::string> received;
    auto threat = mailguard::analyze_email_threat(msg, spf, dkim, dmarc, received);
    assert(threat.score > 0);
    assert(threat.is_malicious);
    std::cout << "All threat analyzer tests passed.\n";
    return 0;
}
