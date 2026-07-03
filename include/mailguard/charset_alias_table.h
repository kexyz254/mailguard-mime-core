// charset_alias_table.h – Charset alias resolution for MIME processing
#ifndef MAILGUARD_CHARSET_ALIAS_TABLE_H
#define MAILGUARD_CHARSET_ALIAS_TABLE_H
#include <string>
#include <unordered_map>
namespace mailguard {
std::string resolve_charset_alias(const std::string& name);
}
#endif
