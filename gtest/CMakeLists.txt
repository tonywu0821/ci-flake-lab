cmake_minimum_required(VERSION 3.20)
project(flake_gtest CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)
FetchContent_Declare(
  googletest
  URL https://github.com/google/googletest/archive/refs/tags/v1.15.2.tar.gz
)
FetchContent_MakeAvailable(googletest)

enable_testing()

add_executable(flake_tests checkout_test.cc session_test.cc)
target_include_directories(flake_tests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(flake_tests PRIVATE GTest::gtest_main)

include(GoogleTest)
gtest_discover_tests(flake_tests)
