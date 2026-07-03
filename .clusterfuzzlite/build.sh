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

check_file() {
    if [ ! -f "$1" ]; then
        echo "FATAL: Required source file missing: $1" >&2
        exit 1
    fi
}

# Automatically collect all existing .cc files under src/
SOURCES=($(ls src/*.cc 2>/dev/null))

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
