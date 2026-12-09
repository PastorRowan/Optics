
cmake_minimum_required(VERSION 3.15.0 FATAL_ERROR)

project(DJson LANGUAGES C CXX)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(BUILD_SHARED_LIBS OFF)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(INCLUDE_DIR "${CMAKE_CURRENT_SOURCE_DIR}")
set(HEADERS
    "${INCLUDE_DIR}/DJson.h"
)

set(SRC_DIR "${CMAKE_CURRENT_SOURCE_DIR}")
set(SOURCES
    "${SRC_DIR}/DJson.cpp"
)

# Library
add_library(DJson STATIC
    ${SOURCES}
    ${HEADERS}
)

target_include_directories(DJson PUBLIC
    "${INCLUDE_DIR}"
)

# Executable
add_executable(DJsonTest
    "${CMAKE_CURRENT_SOURCE_DIR}/main.cpp"
)

target_link_libraries(DJsonTest PRIVATE
    DJson
)

# Amalgamation
set(DIST_DIR "${CMAKE_CURRENT_SOURCE_DIR}/dist")
set(AMALGAMATED_HEADER "${DIST_DIR}/DJson.h")

add_custom_target(amalgamate
    COMMAND
        "${CMAKE_COMMAND}"
        "-DHEADER=${INCLUDE_DIR}/DJson.h"
        "-DSOURCE=${SRC_DIR}/DJson.cpp"
        "-DOUTPUT=${AMALGAMATED_HEADER}"
        -P "${CMAKE_CURRENT_SOURCE_DIR}/Amalgamate.cmake"

    BYPRODUCTS "${AMALGAMATED_HEADER}"

    COMMENT "Generating DJson amalgamation"
    VERBATIM
)
