cmake_minimum_required(VERSION 3.20)

project(NetworkingProject LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(server apps/echo_server.cpp)
add_executable(client apps/echo_client.cpp)

find_package(GTest REQUIRED)
enable_testing()
add_executable(echo_tests tests/echo_test.cpp tests/socket_test.cpp tests/io_test.cpp)
target_link_libraries(echo_tests PRIVATE GTest::gtest_main)
include(GoogleTest)
gtest_discover_tests(echo_tests)