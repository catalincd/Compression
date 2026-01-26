cmake_minimum_required(VERSION 3.20)
project(Compression VERSION 0.1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_executable(Compression
    src/main.cpp
    src/utils.cpp
    src/huffman.cpp
)

target_include_directories(Compression
    PRIVATE ${PROJECT_SOURCE_DIR}/include
)

target_compile_options(Compression PRIVATE
    -Wall -Wextra -Wpedantic
)
