#include "mailguard/received_chain_analyzer.h"
#include <cassert>
#include <iostream>
#include <vector>
int main() {
    std::vector<std::string> chain = {
        "from mx1.example.com by mx2.example.com with ESMTP id 1",
        "from 192.168.1.1 by mx2.example.com with ESMTP id 2"
    };
    auto hops = mailguard::analyze_received_chain(chain);
    assert(hops.size() == 2);
    assert(hops[1].is_suspicious);
    std::cout << "All chain analysis tests passed.\n";
    return 0;
}
