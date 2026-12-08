cmake_minimum_required(VERSION 3.20)
project(cpp-aoc-2026 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Debug)
endif()

# Puzzle inputs live outside this repo, shared with the Kotlin and Rust solutions.
# Baked in as an absolute path so the binaries work from any working directory.
set(AOC_INPUT_DIR "${CMAKE_CURRENT_SOURCE_DIR}/../../advent-of-code-input/2026"
    CACHE PATH "Directory containing dayNN.txt puzzle inputs")

# All solution code (everything in src/ except main.cpp) goes into a library
# shared by the runner and the tests. New dayNN.cpp files are picked up automatically.
file(GLOB AOC_SOURCES CONFIGURE_DEPENDS src/*.cpp)
list(REMOVE_ITEM AOC_SOURCES ${CMAKE_CURRENT_SOURCE_DIR}/src/main.cpp)

add_library(aoc_lib STATIC ${AOC_SOURCES})
target_include_directories(aoc_lib PUBLIC src)
target_compile_definitions(aoc_lib PRIVATE AOC_INPUT_DIR="${AOC_INPUT_DIR}")
target_compile_options(aoc_lib PUBLIC -Wall -Wextra -Wpedantic)

add_executable(aoc src/main.cpp)
target_link_libraries(aoc PRIVATE aoc_lib)

file(GLOB AOC_TEST_SOURCES CONFIGURE_DEPENDS test/*.cpp)
add_executable(aoc_test ${AOC_TEST_SOURCES})
target_link_libraries(aoc_test PRIVATE aoc_lib)
target_include_directories(aoc_test SYSTEM PRIVATE third_party/doctest)

enable_testing()
add_test(NAME aoc_test COMMAND aoc_test)
