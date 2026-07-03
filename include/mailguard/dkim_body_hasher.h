// dkim_body_hasher.h – Computes DKIM body hash per RFC 6376
#ifndef MAILGUARD_DKIM_BODY_HASHER_H
#define MAILGUARD_DKIM_BODY_HASHER_H

#include <string>
#include <vector>

namespace mailguard {

enum class dkim_canon { SIMPLE, RELAXED };

std::vector<uint8_t> dkim_hash_body(const std::string& body, dkim_canon canon);
std::string dkim_body_hash_hex(const std::string& body, dkim_canon canon);

} // namespace mailguard

#endif