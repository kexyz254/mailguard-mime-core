// content_type_serializer.h – Produces canonical Content-Type header values
#ifndef MAILGUARD_CONTENT_TYPE_SERIALIZER_H
#define MAILGUARD_CONTENT_TYPE_SERIALIZER_H

#include <string>
#include <vector>
#include <utility>

namespace mailguard {

std::string serialize_content_type(const std::string& media_type,
                                   const std::vector<std::pair<std::string, std::string>>& params);

} // namespace mailguard

#endif // MAILGUARD_CONTENT_TYPE_SERIALIZER_H