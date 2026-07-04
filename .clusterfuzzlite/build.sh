#!/usr/bin/env bash
set -euo pipefail

: "${SRC:=$PWD}"
: "${OUT:=$SRC/out}"
: "${CC:=clang}"
: "${CXX:=clang++}"
: "${LIB_FUZZING_ENGINE:=-fsanitize=fuzzer}"

mkdir -p "$OUT"
cd "$SRC"

COMMON_FLAGS=(
  -O1
  -g
  -include
  "$SRC/.clusterfuzzlite/fuzz_compat.h"
  -fno-omit-frame-pointer
  -fsanitize=address,undefined
  -Wall
  -Wextra
  -Wno-unused-parameter
)

CXXFLAGS=(
  -std=c++17
  "${COMMON_FLAGS[@]}"
)

INCLUDES=()
[ -d "$SRC/include" ] && INCLUDES+=("-I$SRC/include")
[ -d "$SRC/src" ] && INCLUDES+=("-I$SRC/src")
[ -d "$SRC" ] && INCLUDES+=("-I$SRC")

NATIVE_SOURCES=()

while IFS= read -r f; do
  case "$f" in
    */fuzz/*|*/tests/*|*/test/*|*/examples/*|*/build/*|*/out/*|*/main.cc|*/main.cpp)
      ;;
    *)
      NATIVE_SOURCES+=("$f")
      ;;
  esac
done < <(find "$SRC" -type f \( -name '*.cc' -o -name '*.cpp' -o -name '*.cxx' \) | sort)

OBJ_DIR="$OUT/native_objects"
rm -rf "$OBJ_DIR"
mkdir -p "$OBJ_DIR"

OBJS=()
for src in "${NATIVE_SOURCES[@]}"; do
  obj="$OBJ_DIR/$(echo "${src#$SRC/}" | tr '/.' '__').o"
  "$CXX" "${CXXFLAGS[@]}" "${INCLUDES[@]}" -c "$src" -o "$obj"
  OBJS+=("$obj")
done

for harness in "$SRC"/fuzz/*_fuzzer.cc "$SRC"/fuzz/*_fuzzer.cpp; do
  [ -f "$harness" ] || continue
  name="$(basename "$harness")"
  name="${name%.*}"

  "$CXX" "${CXXFLAGS[@]}" "${INCLUDES[@]}" \
    "$LIB_FUZZING_ENGINE" \
    "${OBJS[@]}" \
    "$harness" \
    -o "$OUT/$name"
done
