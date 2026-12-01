file(GLOB_RECURSE SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp")

add_library(common STATIC ${SOURCES})
target_include_directories(common PUBLIC
    "${CMAKE_CURRENT_SOURCE_DIR}/include")
