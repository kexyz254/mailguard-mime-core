// email_canonicalizer.h – Normalizes email addresses
#ifndef MAILGUARD_EMAIL_CANONICALIZER_H
#define MAILGUARD_EMAIL_CANONICALIZER_H
#include <string>
namespace mailguard {
std::string canonicalize_email(const std::string& addr);
bool emails_equivalent(const std::string& a, const std::string& b);
}
#endif
