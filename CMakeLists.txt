cmake_minimum_required(VERSION 3.16)
project(OOP_Lab1)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_subdirectory(tests)

include_directories(include)

add_library(binary_lib src/Binary.cpp)

add_executable(main_app src/main.cpp)
target_link_libraries(main_app binary_lib)
