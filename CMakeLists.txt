cmake_minimum_required(VERSION 3.12)
project(A1Prime LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(prime STATIC prime.cpp)
target_include_directories(prime PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

add_executable(a1_main main.cpp)
target_link_libraries(a1_main PRIVATE prime)

add_executable(a1_tests test.cpp)
target_link_libraries(a1_tests PRIVATE prime)
