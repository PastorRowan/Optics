
if(NOT DEFINED HEADER OR NOT DEFINED SOURCE OR NOT DEFINED OUTPUT)
    message(FATAL_ERROR "Missing amalgamation arguments")
endif()

if(NOT EXISTS "${HEADER}")
    message(FATAL_ERROR "Header not found: ${HEADER}")
endif()

if(NOT EXISTS "${SOURCE}")
    message(FATAL_ERROR "Source not found: ${SOURCE}")
endif()

file(READ "${HEADER}" HEADER_CONTENT)
file(READ "${SOURCE}" SOURCE_CONTENT)

string(REPLACE
    "#include \"DJson.h\""
    ""
    SOURCE_CONTENT
    "${SOURCE_CONTENT}"
)

get_filename_component(OUTPUT_DIR "${OUTPUT}" DIRECTORY)
file(MAKE_DIRECTORY "${OUTPUT_DIR}")

file(WRITE "${OUTPUT}"
"/*
    DJson - Amalgamated Header
*/

${HEADER_CONTENT}

/* Implementation */

${SOURCE_CONTENT}
")

message(STATUS "Generated: ${OUTPUT}")
