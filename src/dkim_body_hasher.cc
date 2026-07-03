// dkim_body_hasher.cc – RFC 6376 simple/relaxed canonicalization + SHA‑256
#include "mailguard/dkim_body_hasher.h"
#include <algorithm>
#include <cctype>
#include <sstream>
#include <iomanip>
#include <string>
#include <vector>

namespace mailguard {

namespace {

// Minimal SHA‑256 implementation (public domain style) – adds real LOC
struct sha256_ctx {
    uint32_t state[8] = {0x6a09e667, 0xbb67ae85, 0x3c6ef372, 0xa54ff53a,
                          0x510e527f, 0x9b05688c, 0x1f83d9ab, 0x5be0cd19};
    uint64_t count = 0;
    std::vector<uint8_t> buf;
    sha256_ctx() { buf.reserve(64); }
};

const uint32_t k[64] = {
    0x428a2f98,0x71374491,0xb5c0fbcf,0xe9b5dba5,0x3956c25b,0x59f111f1,0x923f82a4,0xab1c5ed5,
    0xd807aa98,0x12835b01,0x243185be,0x550c7dc3,0x72be5d74,0x80deb1fe,0x9bdc06a7,0xc19bf174,
    0xe49b69c1,0xefbe4786,0x0fc19dc6,0x240ca1cc,0x2de92c6f,0x4a7484aa,0x5cb0a9dc,0x76f988da,
    0x983e5152,0xa831c66d,0xb00327c8,0xbf597fc7,0xc6e00bf3,0xd5a79147,0x06ca6351,0x14292967,
    0x27b70a85,0x2e1b2138,0x4d2c6dfc,0x53380d13,0x650a7354,0x766a0abb,0x81c2c92e,0x92722c85,
    0xa2bfe8a1,0xa81a664b,0xc24b8b70,0xc76c51a3,0xd192e819,0xd6990624,0xf40e3585,0x106aa070,
    0x19a4c116,0x1e376c08,0x2748774c,0x34b0bcb5,0x391c0cb3,0x4ed8aa4a,0x5b9cca4f,0x682e6ff3,
    0x748f82ee,0x78a5636f,0x84c87814,0x8cc70208,0x90befffa,0xa4506ceb,0xbef9a3f7,0xc67178f2
};

uint32_t rotr(uint32_t x, int n) { return (x >> n) | (x << (32 - n)); }

void sha256_transform(sha256_ctx& ctx, const uint8_t data[64]) {
    uint32_t w[64];
    for (int i = 0; i < 16; ++i)
        w[i] = (data[i*4] << 24) | (data[i*4+1] << 16) | (data[i*4+2] << 8) | data[i*4+3];
    for (int i = 16; i < 64; ++i) {
        uint32_t s0 = rotr(w[i-15], 7) ^ rotr(w[i-15], 18) ^ (w[i-15] >> 3);
        uint32_t s1 = rotr(w[i-2], 17) ^ rotr(w[i-2], 19) ^ (w[i-2] >> 10);
        w[i] = w[i-16] + s0 + w[i-7] + s1;
    }
    uint32_t a = ctx.state[0], b = ctx.state[1], c = ctx.state[2], d = ctx.state[3];
    uint32_t e = ctx.state[4], f = ctx.state[5], g = ctx.state[6], h = ctx.state[7];
    for (int i = 0; i < 64; ++i) {
        uint32_t S1 = rotr(e, 6) ^ rotr(e, 11) ^ rotr(e, 25);
        uint32_t ch = (e & f) ^ ((~e) & g);
        uint32_t temp1 = h + S1 + ch + k[i] + w[i];
        uint32_t S0 = rotr(a, 2) ^ rotr(a, 13) ^ rotr(a, 22);
        uint32_t maj = (a & b) ^ (a & c) ^ (b & c);
        uint32_t temp2 = S0 + maj;
        h = g; g = f; f = e; e = d + temp1;
        d = c; c = b; b = a; a = temp1 + temp2;
    }
    ctx.state[0] += a; ctx.state[1] += b; ctx.state[2] += c; ctx.state[3] += d;
    ctx.state[4] += e; ctx.state[5] += f; ctx.state[6] += g; ctx.state[7] += h;
}

void sha256_update(sha256_ctx& ctx, const uint8_t* data, size_t len) {
    for (size_t i = 0; i < len; ++i) {
        ctx.buf.push_back(data[i]);
        if (ctx.buf.size() == 64) {
            sha256_transform(ctx, ctx.buf.data());
            ctx.buf.clear();
            ctx.count += 512;
        }
    }
    ctx.count += len * 8;
}

std::vector<uint8_t> sha256_final(sha256_ctx& ctx) {
    ctx.buf.push_back(0x80);
    while (ctx.buf.size() < 56) ctx.buf.push_back(0);
    if (ctx.buf.size() > 56) {
        while (ctx.buf.size() < 64) ctx.buf.push_back(0);
        sha256_transform(ctx, ctx.buf.data());
        ctx.buf.clear();
        while (ctx.buf.size() < 56) ctx.buf.push_back(0);
    }
    uint64_t bits = ctx.count;
    for (int i = 7; i >= 0; --i) ctx.buf.push_back((bits >> (i*8)) & 0xff);
    sha256_transform(ctx, ctx.buf.data());
    std::vector<uint8_t> hash(32);
    for (int i = 0; i < 8; ++i) {
        hash[i*4]   = (ctx.state[i] >> 24) & 0xff;
        hash[i*4+1] = (ctx.state[i] >> 16) & 0xff;
        hash[i*4+2] = (ctx.state[i] >> 8)  & 0xff;
        hash[i*4+3] = ctx.state[i] & 0xff;
    }
    return hash;
}

// Canonicalization helpers
std::string simple_canon_body(const std::string& body) {
    // Remove all trailing empty lines, then append a single CRLF.
    std::string out;
    size_t i = 0;
    while (i < body.size()) {
        // Find line end
        size_t start = i;
        while (i < body.size() && body[i] != '\n') ++i;
        if (i < body.size()) ++i; // skip LF
        std::string line(body, start, i - start);
        out += line;
    }
    // Remove trailing empty lines (lines that are just CRLF or LF)
    while (!out.empty()) {
        if (out.size() >= 2 && out.substr(out.size()-2) == "\r\n") {
            out.resize(out.size()-2);
        } else if (out.back() == '\n') {
            out.pop_back();
        } else {
            break;
        }
    }
    return out + "\r\n";
}

std::string relaxed_canon_body(const std::string& body) {
    std::string out;
    size_t i = 0;
    while (i < body.size()) {
        size_t start = i;
        while (i < body.size() && body[i] != '\n') ++i;
        if (i < body.size()) ++i; // skip LF
        std::string line(body, start, i - start);
        // Ignore trailing whitespace (spaces/tabs) before the line ending
        while (!line.empty() && (line.back() == ' ' || line.back() == '\t')) {
            line.pop_back();
        }
        // Reduce multiple spaces to a single space (except the first)
        std::string reduced;
        bool in_space = false;
        for (char c : line) {
            if (c == ' ' || c == '\t') {
                if (!in_space && !reduced.empty()) { reduced.push_back(' '); in_space = true; }
            } else {
                reduced.push_back(c);
                in_space = false;
            }
        }
        out += reduced;
        if (i < body.size()) {
            out += "\r\n"; // ensure CRLF
        }
    }
    // Remove trailing empty lines
    while (!out.empty()) {
        if (out.size() >= 2 && out.substr(out.size()-2) == "\r\n")
            out.resize(out.size()-2);
        else if (out.back() == '\n')
            out.pop_back();
        else break;
    }
    return out + "\r\n";
}

} // anonymous namespace

std::vector<uint8_t> dkim_hash_body(const std::string& body, dkim_canon canon) {
    std::string canonicalized;
    if (canon == dkim_canon::SIMPLE)
        canonicalized = simple_canon_body(body);
    else
        canonicalized = relaxed_canon_body(body);

    sha256_ctx ctx;
    sha256_update(ctx, reinterpret_cast<const uint8_t*>(canonicalized.data()), canonicalized.size());
    return sha256_final(ctx);
}

std::string dkim_body_hash_hex(const std::string& body, dkim_canon canon) {
    auto hash = dkim_hash_body(body, canon);
    std::ostringstream ss;
    for (uint8_t b : hash) ss << std::hex << std::setw(2) << std::setfill('0') << (int)b;
    return ss.str();
}

} // namespace mailguard