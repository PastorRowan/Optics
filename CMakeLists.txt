
cmake_minimum_required(VERSION 3.15.0 FATAL_ERROR)

project(Optic LANGUAGES C CXX)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(BUILD_SHARED_LIBS OFF)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(CTest)

set(EXTERNAL_DIR "${CMAKE_CURRENT_SOURCE_DIR}/external")

add_subdirectory("${EXTERNAL_DIR}/DJson")
add_subdirectory("${EXTERNAL_DIR}/FLTK")

set(LIBUV_BUILD_SHARED OFF CACHE BOOL "" FORCE)
set(LIBUV_BUILD_TESTS OFF CACHE BOOL "" FORCE)
add_subdirectory("${EXTERNAL_DIR}/libuv")

add_subdirectory("${EXTERNAL_DIR}/tree-sitter")

set(BUILD_TESTING OFF CACHE BOOL "Disable tests" FORCE)
add_subdirectory("${EXTERNAL_DIR}/tree-sitter-c")
add_subdirectory("${EXTERNAL_DIR}/tree-sitter-cpp")

set(INCLUDE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/include")
set(HEADERS
    "${INCLUDE_DIR}/components/CodeEditor.h"
    "${INCLUDE_DIR}/components/CodeWorkspace.h"
    "${INCLUDE_DIR}/components/Header.h"
    "${INCLUDE_DIR}/components/SideBar.h"
    "${INCLUDE_DIR}/components/StatusBar.h"
    "${INCLUDE_DIR}/components/Workspace.h"
    "${INCLUDE_DIR}/indexing/Tags.h"
    "${INCLUDE_DIR}/languages/CppLanguage.h"
    "${INCLUDE_DIR}/languages/LanguageConfig.h"
    "${INCLUDE_DIR}/languages/LanguageHighlighter.h"
    "${INCLUDE_DIR}/languages/LanguageIndexer.h"
    "${INCLUDE_DIR}/helpers.h"
    "${INCLUDE_DIR}/MainWindow.h"
)

set(SRC_DIR "${CMAKE_CURRENT_SOURCE_DIR}/src")
set(SOURCES
    "${SRC_DIR}/components/CodeEditor.cpp"
    "${SRC_DIR}/components/CodeWorkspace.cpp"
    "${SRC_DIR}/components/Header.cpp"
    "${SRC_DIR}/components/SideBar.cpp"
    "${SRC_DIR}/components/StatusBar.cpp"
    "${SRC_DIR}/components/Workspace.cpp"
    "${SRC_DIR}/indexing/Tags.cpp"
    "${SRC_DIR}/languages/CppLanguage.cpp"
    "${SRC_DIR}/languages/LanguageConfig.cpp"
    "${SRC_DIR}/languages/LanguageHighlighter.cpp"
    "${SRC_DIR}/languages/LanguageIndexer.cpp"
    "${SRC_DIR}/helpers.cpp"
    "${SRC_DIR}/MainWindow.cpp"
)

# Executable
add_executable(Optics
    "${CMAKE_CURRENT_SOURCE_DIR}/main.cpp"
    ${SOURCES}
)

# Include
target_include_directories(Optics PRIVATE
    "${INCLUDE_DIR}"
)

# Link dependencies
target_link_libraries(Optics PRIVATE
    DJson
    fltk
    tree-sitter
    tree-sitter-c
    tree-sitter-cpp
    uv_a
)

message(STATUS "SOURCE DIR: ${CMAKE_SOURCE_DIR}")
message(STATUS "CURRENT SOURCE DIR: ${CMAKE_CURRENT_SOURCE_DIR}")
message(STATUS "BINARY DIR: ${CMAKE_BINARY_DIR}")
message(STATUS "CURRENT BINARY DIR: ${CMAKE_CURRENT_BINARY_DIR}")
message(STATUS "")
