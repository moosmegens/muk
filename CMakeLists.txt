cmake_minimum_required(VERSION 3.16)

project(muk LANGUAGES C)

set(CMAKE_C_STANDARD 90)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

add_subdirectory(core)

add_executable(muk_main
        main.c
)
target_link_libraries(muk_main PRIVATE muk_core)