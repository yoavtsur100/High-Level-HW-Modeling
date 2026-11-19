cmake_minimum_required(VERSION 4.2)
project(CLion C)
set(CMAKE_C_STANDARD 11)

# tb.c includes top.c, which includes the other modules.
# So only tb.c is compiled; the rest are listed just so CLion recognizes them.
file(GLOB_RECURSE MODEL_FILES
		"HLM/source/*.c"
		"HLM/header/*.h"
		"HLM/lib/*.h"
)
set_source_files_properties(${MODEL_FILES} PROPERTIES HEADER_FILE_ONLY TRUE)

include_directories(
		${CMAKE_CURRENT_SOURCE_DIR}/HLM/header
		${CMAKE_CURRENT_SOURCE_DIR}/HLM/lib
)

add_executable(CLion HLM/tb.c ${MODEL_FILES})