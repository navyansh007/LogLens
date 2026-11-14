cmake_minimum_required(VERSION 3.14)
project(loglens CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Build with optimizations unless asked otherwise.
if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
  set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)
endif()

include(FetchContent)
set(FTXUI_BUILD_DOCS OFF CACHE BOOL "" FORCE)
set(FTXUI_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(FTXUI_ENABLE_INSTALL OFF CACHE BOOL "" FORCE)
FetchContent_Declare(ftxui
  GIT_REPOSITORY https://github.com/ArthurSonzogni/FTXUI
  GIT_TAG v5.0.0
)
FetchContent_MakeAvailable(ftxui)

add_executable(loglens
  src/main.cpp
  src/filter.cpp
  src/parser.cpp
  src/reader.cpp
  src/stats.cpp
  src/ui.cpp
)
target_link_libraries(loglens PRIVATE ftxui::component)

enable_testing()
add_executable(test_parser tests/test_parser.cpp src/parser.cpp)
add_test(NAME parser COMMAND test_parser)

add_executable(test_filter tests/test_filter.cpp src/filter.cpp)
add_test(NAME filter COMMAND test_filter)

add_executable(test_stats tests/test_stats.cpp src/stats.cpp)
add_test(NAME stats COMMAND test_stats)

add_executable(test_reader tests/test_reader.cpp src/reader.cpp)
add_test(NAME reader COMMAND test_reader)
