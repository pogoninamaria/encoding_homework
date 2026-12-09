cmake_minimum_required(VERSION 3.20)
project(des-cipher LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(cipher main.cpp Blowfish.cpp IDEA_Popova.cpp rc5.cpp)

if(CMAKE_CXX_COMPILER_ID MATCHES "Clang|GNU")
    target_compile_options(cipher PRIVATE -Wall -Wextra -Wpedantic)
endif()