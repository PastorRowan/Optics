
cmake_minimum_required(VERSION 3.15.0 FATAL_ERROR)

project(Optics LANGUAGES C CXX)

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

# Tree-sitter C grammar
add_library(tree-sitter-c STATIC
    "${EXTERNAL_DIR}/tree-sitter-c/src/parser.c"
)

target_include_directories(tree-sitter-c PUBLIC
    "${EXTERNAL_DIR}/tree-sitter-c/src"
)

target_link_libraries(tree-sitter-c PUBLIC
    tree-sitter
)

# Tree-sitter C++ grammar
add_library(tree-sitter-cpp STATIC
    "${EXTERNAL_DIR}/tree-sitter-cpp/src/parser.c"
    "${EXTERNAL_DIR}/tree-sitter-cpp/src/scanner.c"
)

target_include_directories(tree-sitter-cpp PUBLIC
    "${EXTERNAL_DIR}/tree-sitter-cpp/src"
)

target_link_libraries(tree-sitter-cpp PUBLIC tree-sitter)

set(INCLUDE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/include")
set(HEADERS
    "${INCLUDE_DIR}/components/CodeEditor.h"
    "${INCLUDE_DIR}/components/CodeWorkspace.h"
    "${INCLUDE_DIR}/components/Header.h"
    "${INCLUDE_DIR}/components/SideBar.h"
    "${INCLUDE_DIR}/components/StatusBar.h"
    "${INCLUDE_DIR}/components/Workspace.h"
    "${INCLUDE_DIR}/dialogues/chooseFolderDialogue.h"
    "${INCLUDE_DIR}/indexing/TagsManager.h"
    "${INCLUDE_DIR}/languages/CLanguage.h"
    "${INCLUDE_DIR}/languages/CppLanguage.h"
    "${INCLUDE_DIR}/languages/getLanguageConfig.h"
    "${INCLUDE_DIR}/languages/LanguageConfig.h"
    "${INCLUDE_DIR}/languages/LanguageHighlighter.h"
    "${INCLUDE_DIR}/languages/LanguageIndexer.h"
    "${INCLUDE_DIR}/helpers.h"
    "${INCLUDE_DIR}/MainWindow.h"
    "${INCLUDE_DIR}/Tags.h"
)

set(SRC_DIR "${CMAKE_CURRENT_SOURCE_DIR}/src")
set(SOURCES
    "${SRC_DIR}/components/CodeEditor.cpp"
    "${SRC_DIR}/components/CodeWorkspace.cpp"
    "${SRC_DIR}/components/Header.cpp"
    "${SRC_DIR}/components/SideBar.cpp"
    "${SRC_DIR}/components/StatusBar.cpp"
    "${SRC_DIR}/components/Workspace.cpp"
    "${SRC_DIR}/dialogues/chooseFolderDialogue.cpp"
    "${SRC_DIR}/indexing/TagsManager.cpp"
    "${SRC_DIR}/languages/CLanguage.cpp"
    "${SRC_DIR}/languages/CppLanguage.cpp"
    "${SRC_DIR}/languages/getLanguageConfig.cpp"
    "${SRC_DIR}/languages/LanguageConfig.cpp"
    "${SRC_DIR}/languages/LanguageHighlighter.cpp"
    "${SRC_DIR}/languages/LanguageIndexer.cpp"
    "${SRC_DIR}/helpers.cpp"
    "${SRC_DIR}/MainWindow.cpp"
    "${SRC_DIR}/Tags.cpp"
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
    uv_a
    tree-sitter
    tree-sitter-c
    tree-sitter-cpp
)

message(STATUS "SOURCE DIR: ${CMAKE_SOURCE_DIR}")
message(STATUS "CURRENT SOURCE DIR: ${CMAKE_CURRENT_SOURCE_DIR}")
message(STATUS "BINARY DIR: ${CMAKE_BINARY_DIR}")
message(STATUS "CURRENT BINARY DIR: ${CMAKE_CURRENT_BINARY_DIR}")
message(STATUS "")
