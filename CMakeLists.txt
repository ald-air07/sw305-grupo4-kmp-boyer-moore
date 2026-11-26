cmake_minimum_required(VERSION 3.16)
project(strmatch LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
if(NOT CMAKE_BUILD_TYPE)
  set(CMAKE_BUILD_TYPE Release)
endif()

add_library(strmatch src/naive.cpp src/kmp.cpp src/boyer_moore.cpp)
target_include_directories(strmatch PUBLIC include)
target_compile_options(strmatch PRIVATE -Wall -Wextra -Wpedantic)

add_executable(test_strmatch tests/test_strmatch.cpp)
target_link_libraries(test_strmatch strmatch)
add_executable(bench bench/bench.cpp)
target_link_libraries(bench strmatch)
add_executable(strmatch_cli apps/strmatch_cli.cpp)
target_link_libraries(strmatch_cli strmatch)
add_executable(dna_motif apps/dna_motif.cpp)
target_link_libraries(dna_motif strmatch)

enable_testing()
add_test(NAME correctness COMMAND test_strmatch)
