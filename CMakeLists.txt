cmake_minimum_required(VERSION 3.16)

project(sliders
    VERSION 1.0
    LANGUAGES C
)

set(CMAKE_C_STANDARD 17)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

add_library(libs
    src/utils.c
)

target_include_directories(libs PUBLIC
    include
)

add_executable(sliders
    src/main.c
)

target_link_libraries(sliders PRIVATE libs)
