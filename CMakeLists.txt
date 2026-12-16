cmake_minimum_required(VERSION 3.16)
project(redisclone LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Release)
endif()

option(REDISCLONE_SANITIZE "Build with AddressSanitizer and UBSan" OFF)
option(REDISCLONE_BUILD_TESTS "Build tests" ON)
option(REDISCLONE_WERROR "Treat warnings as errors." OFF)

# Flags shared by all targets
add_library(redisclone_options INTERFACE)
target_compile_options(redisclone_options INTERFACE -Wall -Wextra -Wpedantic)
if(REDISCLONE_WERROR)
    target_compile_options(redisclone_options INTERFACE -Werror)
endif()
if(REDISCLONE_SANITIZE)
    target_compile_options(redisclone_options INTERFACE 
        -fsanitize=address,undefined
        -fno-omit-frame-pointer
        -fno-sanitize-recover=undefined)
    target_link_options(redisclone_options INTERFACE 
        -fsanitize=address,undefined)
endif()

add_executable(redisclone src/main.cpp)
target_link_libraries(redisclone PRIVATE redisclone_options)

if(REDISCLONE_BUILD_TESTS)
    include(FetchContent)
    FetchContent_Declare(googletest URL https://github.com/google/googletest/archive/refs/tags/release-1.14.0.zip)
    FetchContent_MakeAvailable(googletest)

    enable_testing()
    add_executable(tests tests/smoke_test.cpp)
    target_link_libraries(tests PRIVATE redisclone_options GTest::gtest_main)
    include(GoogleTest)
    gtest_discover_tests(tests)
endif()