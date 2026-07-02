#!/bin/bash
set -euo pipefail

SRC="${SRC:-$(cd "$(dirname "$0")/.." && pwd)}"
OUT="${OUT:-/tmp/mailguard-fuzz-out}"
CXX="${CXX:-clang++}"
SANITIZER="${SANITIZER:-address}"

mkdir -p "$OUT"

COMMON_FLAGS="-std=c++17 -O1 -g -I${SRC}/include -Wall -Wextra -Wpedantic"

case "$SANITIZER" in
  address)
    SAN_FLAGS="-fsanitize=address -fno-omit-frame-pointer"
    SAN_LINK="-fsanitize=address"
    ;;
  undefined)
    SAN_FLAGS="-fsanitize=undefined"
    SAN_LINK="-fsanitize=undefined"
    ;;
  *)
    SAN_FLAGS="-fsanitize=address -fno-omit-frame-pointer"
    SAN_LINK="-fsanitize=address"
    ;;
esac

FUZZ_ENGINE="${LIB_FUZZING_ENGINE:--fsanitize=fuzzer}"

SOURCES=(
  "${SRC}/src/byte_view.cc"
)

OBJS=()

for src in "${SOURCES[@]}"; do
  obj="${OUT}/$(basename "$src" .cc).o"
  "$CXX" $COMMON_FLAGS $SAN_FLAGS -c "$src" -o "$obj"
  OBJS+=("$obj")
done

for harness in "${SRC}"/fuzz/*_fuzzer.cc; do
  [ -e "$harness" ] || continue
  name="$(basename "$harness" .cc)"
  "$CXX" $COMMON_FLAGS $SAN_FLAGS "$harness" "${OBJS[@]}" $SAN_LINK $FUZZ_ENGINE -o "${OUT}/${name}"
done

ls -lh "$OUT"
