cmake_minimum_required(VERSION 3.10)

project(CDB)

file(GLOB_RECURSE CDB_SOURCE_FILES
    "Source/CDB/Private/*.c"
)

file(GLOB_RECURSE CDB_HEADER_FILES
    "Source/CDB/Public/*.h"
)

add_executable(CDB ${CDB_SOURCE_FILES} ${CDB_HEADER_FILES})

target_include_directories(CDB
    PUBLIC Source/CDB/Public
    PRIVATE Source/CDB/Private
)

target_compile_features(CDB PRIVATE c_std_11)