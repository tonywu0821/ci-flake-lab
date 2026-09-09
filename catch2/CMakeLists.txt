cmake_minimum_required(VERSION 3.20)
project(flake_catch2 CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)
FetchContent_Declare(
  Catch2
  URL https://github.com/catchorg/Catch2/archive/refs/tags/v3.7.1.tar.gz
)
FetchContent_MakeAvailable(Catch2)

add_executable(flake_tests checkout_test.cpp session_test.cpp)
target_include_directories(flake_tests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(flake_tests PRIVATE Catch2::Catch2WithMain)
