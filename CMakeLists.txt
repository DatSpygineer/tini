cmake_minimum_required(VERSION 4.0)

project(tini_test)

set(CMAKE_CXX_STANDARD 23)

add_executable(tini_test test/main.cpp test/dummy.cpp)
include_directories(src)