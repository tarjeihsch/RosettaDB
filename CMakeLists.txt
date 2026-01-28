cmake_minimum_required(VERSION 3.10)

project(RosettaDB)

file(GLOB_RECURSE RDB_SOURCE_FILES
    "Source/RosettaDB/Private/*.c"
)

file(GLOB_RECURSE RDB_HEADER_FILES
    "Source/RosettaDB/Public/*.h"
)

add_executable(RosettaDB ${RDB_SOURCE_FILES} ${RDB_HEADER_FILES})

target_include_directories(RosettaDB
    PUBLIC Source/RosettaDB/Public
    PRIVATE Source/RosettaDB/Private
)

target_compile_features(RosettaDB PRIVATE c_std_11)