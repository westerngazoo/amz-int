# Amazon SDE Prep — root build
#
# Quick start:
#   cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
#   cmake --build build
#   ctest --test-dir build --output-on-failure
#
# Each exercise lives in topics/<topic>/exercises/<name>/ and is registered
# automatically as a CTest test via add_exercise(<name>) in the topic's
# CMakeLists.txt. After config, list tests with:
#   ctest --test-dir build -N
#
# Run a single exercise:
#   ctest --test-dir build -R 01-programming-language/pointers --output-on-failure
#
# Debug builds enable AddressSanitizer + UndefinedBehaviorSanitizer on
# GCC/Clang so memory and integer-overflow bugs blow up loudly during
# study, which is the whole point.

cmake_minimum_required(VERSION 3.20)

project(amazon_sde_prep
  LANGUAGES C CXX
  DESCRIPTION "Amazon SDE interview prep — primarily C, with side-by-side C++ comparison exercises"
)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

# C++ is opt-in per exercise (only built when solution.cpp / test.cpp
# exists). C++17 covers everything we need for language-comparison
# exercises: lambdas, std::find_if, structured bindings, std::optional.
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
  set(CMAKE_BUILD_TYPE Debug CACHE STRING "Build type" FORCE)
endif()

# Strict warnings — interview-grade hygiene.
# Generator expressions guard the C-only warnings so g++ doesn't
# complain about "command-line option ignored when compiling C++".
if(CMAKE_C_COMPILER_ID MATCHES "GNU|Clang|AppleClang")
  add_compile_options(
    -Wall -Wextra -Wpedantic
    -Wshadow -Wconversion -Wsign-conversion
    -Wnull-dereference
    -Wcast-align -Wcast-qual
    -Wformat=2
    -Werror=return-type
    $<$<COMPILE_LANGUAGE:C>:-Wstrict-prototypes>
    $<$<COMPILE_LANGUAGE:C>:-Wmissing-prototypes>
    $<$<COMPILE_LANGUAGE:C>:-Werror=implicit-function-declaration>
  )
elseif(CMAKE_C_COMPILER_ID STREQUAL "MSVC")
  add_compile_options(/W4 /permissive-)
endif()

# Sanitizers in Debug — catch UB and memory bugs while we study.
option(AMAZON_PREP_SANITIZE "Enable ASan + UBSan in Debug builds" ON)
if(AMAZON_PREP_SANITIZE
   AND CMAKE_C_COMPILER_ID MATCHES "GNU|Clang|AppleClang"
   AND CMAKE_BUILD_TYPE STREQUAL "Debug")
  add_compile_options(-fsanitize=address,undefined -fno-omit-frame-pointer -g)
  add_link_options(-fsanitize=address,undefined)
endif()

list(APPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/cmake")
include(AmazonPrep)

enable_testing()

add_subdirectory(toolkit)
add_subdirectory(topics)

# Convenience: `cmake --build build --target run-all` builds every
# exercise + toolkit test and runs the full ctest suite.
add_custom_target(run-all
  COMMAND "${CMAKE_CTEST_COMMAND}" --output-on-failure
  WORKING_DIRECTORY "${CMAKE_BINARY_DIR}"
  VERBATIM
  USES_TERMINAL)
