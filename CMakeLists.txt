cmake_minimum_required(VERSION 3.14)
project(loglens CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(loglens
  src/main.cpp
  src/filter.cpp
  src/parser.cpp
  src/stats.cpp
)

enable_testing()
add_executable(test_parser tests/test_parser.cpp src/parser.cpp)
add_test(NAME parser COMMAND test_parser)

add_executable(test_filter tests/test_filter.cpp src/filter.cpp)
add_test(NAME filter COMMAND test_filter)

add_executable(test_stats tests/test_stats.cpp src/stats.cpp)
add_test(NAME stats COMMAND test_stats)
