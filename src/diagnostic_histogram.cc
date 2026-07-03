// diagnostic_histogram.cc – Attachment histogram builder
#include "mailguard/diagnostic_histogram.h"
#include "mailguard/attachment_index.h"
#include <map>
namespace mailguard {
std::vector<histogram_entry> build_attachment_histogram(const parsed_message& msg) {
    auto attachments = index_attachments(msg);
    std::map<std::string, std::pair<size_t, size_t>> type_map;
    for (const auto& att : attachments) {
        auto& entry = type_map[att.mime_type];
        entry.first++;
        entry.second += att.size;
    }
    std::vector<histogram_entry> result;
    for (const auto& kv : type_map) {
        result.push_back({kv.first, kv.second.first, kv.second.second});
    }
    return result;
}
}