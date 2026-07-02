// corpus_generator.h – Generates diverse MIME messages for fuzzing seeds
#ifndef MAILGUARD_CORPUS_GENERATOR_H
#define MAILGUARD_CORPUS_GENERATOR_H
#include <string>
#include <vector>
namespace mailguard {
std::string generate_simple_text_message();
std::string generate_multipart_alternative();
std::string generate_multipart_mixed_with_attachment();
std::string generate_message_with_encoded_subject();
std::string generate_message_with_long_header();
std::string generate_message_with_many_recipients(int count);
std::string generate_message_with_nested_multipart();
std::string generate_message_with_invalid_boundary();
std::string generate_message_with_missing_colon();
std::vector<std::string> generate_all_corpus_files();
}
#endif