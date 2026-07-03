#include "mailguard/auth_verdict.h"
#include <cassert>
#include <iostream>
int main() {
    std::string spf = "v=spf1 mx -all";
    std::vector<mailguard::dkim_signature> sigs;
    mailguard::dkim_signature sig;
    sig.domain = "example.com";
    sigs.push_back(sig);
    std::string dmarc = "v=DMARC1; p=reject; rua=mailto:dmarc@example.com";
    auto res = mailguard::evaluate_auth(spf, sigs, dmarc, "example.com");
    assert(res.spf_pass);
    assert(res.dkim_pass);
    assert(res.dmarc_pass);
    assert(res.disposition == "reject");
    std::cout << "All auth verdict tests passed.\n";
    return 0;
}
