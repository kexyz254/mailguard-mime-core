#!/bin/bash -eu
SRC="${SRC:-$PWD}"
OUT="${OUT:-$SRC/out}"
mkdir -p "$OUT"

CXX="${CXX:-clang++}"
CXXFLAGS="${CXXFLAGS:--std=c++17 -O1 -g -Wall}"
SANITIZER="${SANITIZER:-address}"
if [ "$SANITIZER" = "address" ]; then
    SAN_FLAGS="-fsanitize=address -fno-omit-frame-pointer"
elif [ "$SANITIZER" = "undefined" ]; then
    SAN_FLAGS="-fsanitize=undefined"
else
    SAN_FLAGS=""
fi

LIB_FUZZING_ENGINE="${LIB_FUZZING_ENGINE:--fsanitize=fuzzer}"

SOURCES=(
    tests/mailguard_end_to_end_tests.cc
    src/received_chain_analyzer.cc
    src/charset_converter.cc
    src/mime_sniffer.cc
    src/magic_byte_detector.cc
    src/mime_header_codec.cc
    src/charset_alias_table.cc
    src/smtp_command_parser.cc
    src/email_canonicalizer.cc
    src/mime_lookup_tables.cc
    src/mime_core_table.cc
    src/mime_core_table.cc
    src/message_builder.cc
    src/byte_view.cc
    src/line_reader.cc
    src/rfc822_header.cc
    src/header_params.cc
    src/address_parser.cc
    src/mime_boundary.cc
    src/transfer_encoding.cc
    src/base64_decoder.cc
    src/quoted_printable.cc
    src/multipart_parser.cc
    src/message_parser.cc
    src/attachment_index.cc
    src/url_extractor.cc
    src/security_policy.cc
    src/diagnostic_report.cc
    src/mime_encoded_word.cc
    src/content_disposition.cc
    src/mime_date_parser.cc
    src/rfc2231_parameter_parser.cc
    src/dkim_signature_parser.cc
    src/message_id_parser.cc
    src/mime_type_utils.cc
    src/received_header_parser.cc
    src/content_type_parser.cc
    src/smtp_conversation_parser.cc
    src/email_validator.cc
    src/html_detector.cc
    src/corpus_generator.cc
    src/dkim_body_hasher.cc
    src/spf_record_parser.cc
    src/dmarc_record_parser.cc
    src/html_sanitizer.cc
)

OBJECTS=()
for src in "${SOURCES[@]}"; do
    obj="$OUT/$(basename "$src" .cc).o"
    $CXX $CXXFLAGS $SAN_FLAGS -Iinclude -c "$src" -o "$obj"
    OBJECTS+=("$obj")
done

HARNESSES=(
    fuzz/message_fuzzer.cc
    fuzz/header_fuzzer.cc
    fuzz/multipart_fuzzer.cc
    fuzz/transfer_encoding_fuzzer.cc
    fuzz/address_fuzzer.cc
    fuzz/security_policy_fuzzer.cc
)

for harness in "${HARNESSES[@]}"; do
    name=$(basename "$harness" .cc)
    $CXX $CXXFLAGS $SAN_FLAGS -Iinclude $LIB_FUZZING_ENGINE "$harness" "${OBJECTS[@]}" -o "$OUT/$name"
done

echo "Built all fuzz targets in $OUT"