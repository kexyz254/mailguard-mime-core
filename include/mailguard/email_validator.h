// email_validator.h – Full RFC 5321/5322 email address validation
#ifndef MAILGUARD_EMAIL_VALIDATOR_H
#define MAILGUARD_EMAIL_VALIDATOR_H

#include <string>
#include <vector>

namespace mailguard {

struct validation_error {
    size_t position;
    std::string message;
};

std::vector<validation_error> validate_email_address(const std::string& addr);

} // namespace mailguard

#endif