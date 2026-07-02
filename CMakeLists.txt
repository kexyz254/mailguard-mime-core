cmake_minimum_required(VERSION 3.21)
project(mailguard-mime-core VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Library
add_library(mailguard STATIC)
target_include_directories(mailguard PUBLIC include)

file(GLOB_RECURSE MAILGUARD_SOURCES src/*.cc)
target_sources(mailguard PRIVATE ${MAILGUARD_SOURCES})

# Fuzz targets (built only when fuzzing engine is requested)
option(BUILD_FUZZERS "Build fuzz harnesses" OFF)
if(BUILD_FUZZERS)
    if(NOT DEFINED ENV{LIB_FUZZING_ENGINE})
        message(FATAL_ERROR "LIB_FUZZING_ENGINE not set")
    endif()
    set(FUZZ_FLAGS -g -O1 -fsanitize=fuzzer,address,undefined)

    add_executable(message_fuzzer fuzz/message_fuzzer.cc)
    target_link_libraries(message_fuzzer mailguard $ENV{LIB_FUZZING_ENGINE})
    target_compile_options(message_fuzzer PRIVATE ${FUZZ_FLAGS})

    add_executable(header_fuzzer fuzz/header_fuzzer.cc)
    target_link_libraries(header_fuzzer mailguard $ENV{LIB_FUZZING_ENGINE})
    target_compile_options(header_fuzzer PRIVATE ${FUZZ_FLAGS})

    add_executable(multipart_fuzzer fuzz/multipart_fuzzer.cc)
    target_link_libraries(multipart_fuzzer mailguard $ENV{LIB_FUZZING_ENGINE})
    target_compile_options(multipart_fuzzer PRIVATE ${FUZZ_FLAGS})

    add_executable(transfer_encoding_fuzzer fuzz/transfer_encoding_fuzzer.cc)
    target_link_libraries(transfer_encoding_fuzzer mailguard $ENV{LIB_FUZZING_ENGINE})
    target_compile_options(transfer_encoding_fuzzer PRIVATE ${FUZZ_FLAGS})

    add_executable(address_fuzzer fuzz/address_fuzzer.cc)
    target_link_libraries(address_fuzzer mailguard $ENV{LIB_FUZZING_ENGINE})
    target_compile_options(address_fuzzer PRIVATE ${FUZZ_FLAGS})

    add_executable(security_policy_fuzzer fuzz/security_policy_fuzzer.cc)
    target_link_libraries(security_policy_fuzzer mailguard $ENV{LIB_FUZZING_ENGINE})
    target_compile_options(security_policy_fuzzer PRIVATE ${FUZZ_FLAGS})
endif()

# Tests (using Google Test)
option(BUILD_TESTS "Build unit tests" OFF)
if(BUILD_TESTS)
    find_package(GTest REQUIRED)
    enable_testing()

    add_executable(mailguard_tests
        tests/mailguard_header_tests.cc
        tests/mailguard_multipart_tests.cc
        tests/mailguard_encoding_tests.cc
        tests/mailguard_message_tests.cc
        tests/mailguard_policy_tests.cc
    )
    target_link_libraries(mailguard_tests mailguard GTest::gtest_main)
    include(GoogleTest)
    gtest_discover_tests(mailguard_tests)
endif()
