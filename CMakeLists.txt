cmake_minimum_required(VERSION 3.16)
project(mailguard_mime_core VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(BUILD_TESTS "Build regression tests" ON)
option(BUILD_FUZZERS "Build libFuzzer harnesses" OFF)

add_library(mailguard_mime_core STATIC
  src/byte_view.cc
)

target_include_directories(mailguard_mime_core PUBLIC
  ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_compile_options(mailguard_mime_core PRIVATE
  -Wall
  -Wextra
  -Wpedantic
)

if (BUILD_TESTS)
  enable_testing()
endif()

if (BUILD_FUZZERS)
  function(add_mailguard_fuzzer name source)
    add_executable(${name} ${source})
    target_link_libraries(${name} PRIVATE mailguard_mime_core)
    target_compile_options(${name} PRIVATE -fsanitize=fuzzer,address)
    target_link_options(${name} PRIVATE -fsanitize=fuzzer,address)
  endfunction()
endif()
