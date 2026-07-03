#!/bin/bash -eu

echo "=== MailGuard MIME Core Fuzz Build ==="
SRC="${SRC:-$PWD}"
OUT="${OUT:-$SRC/out}"
mkdir -p "$OUT"
echo "SRC=$SRC"
echo "OUT=$OUT"

CXX="${CXX:-clang++}"
CXXFLAGS="${CXXFLAGS:--std=c++17 -O1 -g -Wall}"
SANITIZER="${SANITIZER:-address}"
echo "CXX=$CXX"
echo "SANITIZER=$SANITIZER"
echo "CXXFLAGS=$CXXFLAGS"

if [ "$SANITIZER" = "address" ]; then
    SAN_FLAGS="-fsanitize=address -fno-omit-frame-pointer"
elif [ "$SANITIZER" = "undefined" ]; then
    SAN_FLAGS="-fsanitize=undefined"
else
    SAN_FLAGS=""
fi

LIB_FUZZING_ENGINE="${LIB_FUZZING_ENGINE:--fsanitize=fuzzer}"
echo "LIB_FUZZING_ENGINE=$LIB_FUZZING_ENGINE"

# Error checking function
check_file() {
    if [ ! -f "$1" ]; then
        echo "FATAL: Required source file missing: $1" >&2
        exit 1
    fi
}

SOURCES=(
    src/email_threat_analyzer.cc
    src/auth_verdict.cc
    src/mime_type_registry.cc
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
    src/mime_lookup_tables.cc
    src/mime_core_table.cc
    src/message_builder.cc
    src/smtp_command_parser.cc
    src/email_canonicalizer.cc
    src/mime_header_codec.cc
    src/charset_alias_table.cc
    src/magic_byte_detector.cc
    src/mime_sniffer.cc
    src/charset_converter.cc
    src/received_chain_analyzer.cc
    src/html_sanitizer.cc
    src/diagnostic_histogram.cc
    tests/mailguard_end_to_end_tests.cc
    src/message_sanitizer.cc
    src/mime_walker.cc
    src/mime_part_builder.cc
    src/content_type_serializer.cc
    src/mime_version_validator.cc
    src/disposition_serializer.cc
)

echo "=== Building library objects ==="
OBJECTS=()
for src in "${SOURCES[@]}"; do
    check_file "$src"
    obj="$OUT/$(basename "$src" .cc).o"
    echo "  Compiling $src -> $obj"
    $CXX $CXXFLAGS $SAN_FLAGS -I"${SRC}/include" -c "$src" -o "$obj"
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

echo "=== Building fuzz targets ==="
for harness in "${HARNESSES[@]}"; do
    check_file "$harness"
    name=$(basename "$harness" .cc)
    echo "  Linking $name"
    $CXX $CXXFLAGS $SAN_FLAGS -I"${SRC}/include" $LIB_FUZZING_ENGINE "$harness" "${OBJECTS[@]}" -o "$OUT/$name"
done

echo "=== Built all fuzz targets in $OUT ==="