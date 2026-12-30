cmake_minimum_required(VERSION 3.28)
project(ofc_solver LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 26)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/bin)

add_executable(fantasy simulation/fantasy.cc)
target_include_directories(fantasy PRIVATE ${CMAKE_SOURCE_DIR})
target_compile_options(fantasy PRIVATE -O3 -g -Wall -Wextra -Wpedantic -Werror)

include(FetchContent)
FetchContent_Declare(googletest
  URL https://github.com/google/googletest/archive/refs/tags/v1.17.0.tar.gz
  SYSTEM
  EXCLUDE_FROM_ALL
)
FetchContent_MakeAvailable(googletest)

file(GLOB_RECURSE TEST_SOURCES CONFIGURE_DEPENDS tests/*.cc)
add_executable(fantasy_tests EXCLUDE_FROM_ALL ${TEST_SOURCES})
target_include_directories(fantasy_tests PRIVATE ${CMAKE_SOURCE_DIR})
target_compile_options(fantasy_tests PRIVATE -g -Wall -Wextra -Wpedantic -Werror)
target_link_libraries(fantasy_tests PRIVATE GTest::gtest_main)

# Builds and runs all tests: ninja -C build tests
add_custom_target(tests COMMAND fantasy_tests USES_TERMINAL)
