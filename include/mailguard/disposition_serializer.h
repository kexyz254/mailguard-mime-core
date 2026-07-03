// disposition_serializer.h – Canonical Content-Disposition header builder
#ifndef MAILGUARD_DISPOSITION_SERIALIZER_H
#define MAILGUARD_DISPOSITION_SERIALIZER_H

#include <string>
#include <vector>
#include <utility>

namespace mailguard {

std::string serialize_content_disposition(
    const std::string& disposition_type,
    const std::vector<std::pair<std::string, std::string>>& params);

} // namespace mailguard

#endif