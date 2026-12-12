cmake_minimum_required(VERSION 3.16)

project(muk LANGUAGES C)

add_subdirectory(core)

add_executable(muk_main
        main.c
)

set_target_properties(muk_main PROPERTIES
        C_STANDARD 11
        C_STANDARD_REQUIRED ON
        C_EXTENSIONS OFF
)

target_link_libraries(muk_main PRIVATE muk_core)