// diagnostic_histogram.h – Attachment type/size histogram for diagnostics
#ifndef MAILGUARD_DIAGNOSTIC_HISTOGRAM_H
#define MAILGUARD_DIAGNOSTIC_HISTOGRAM_H
#include "mailguard/message_parser.h"
#include <string>
#include <map>
#include <vector>
namespace mailguard {
struct histogram_entry {
    std::string mime_type;
    size_t count;
    size_t total_size;
};
std::vector<histogram_entry> build_attachment_histogram(const parsed_message& msg);
}
#endif