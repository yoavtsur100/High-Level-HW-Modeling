cmake_minimum_required(VERSION 4.2)
project(CLion C)
set(CMAKE_C_STANDARD 11)

# Each tb_vx.c includes top.c, which includes the other modules.
# So only the testbench is compiled; the rest are listed just so CLion recognizes them.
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

# One executable per testbench (choose tb_v1 / tb_v2 in CLion's run configuration)
add_executable(tb_v1 HLM/tb_v1.c ${MODEL_FILES})   # -> output/list_v1.txt
add_executable(tb_v2 HLM/tb_v2.c ${MODEL_FILES})   # -> output/list_v2.txt