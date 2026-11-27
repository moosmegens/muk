file(GLOB_RECURSE CORE_SOURCES CONFIGURE_DEPENDS
        "${CMAKE_CURRENT_SOURCE_DIR}/src/*.c"
)

add_library(muk_core STATIC ${CORE_SOURCES})

target_include_directories(muk_core PUBLIC
        "${CMAKE_CURRENT_SOURCE_DIR}/include"
)