# ./lib/logging_lib/CMakeLists.txt

cmake_minimum_required(VERSION 3.10.2)

project(logging_lib VERSION 1.0 LANGUAGES C DESCRIPTION "Logging library for configuration data.")

add_library(logging_lib STATIC
    src/logging_file.c
)

target_include_directories(logging_lib
    PUBLIC
        include
        ../parser_lib/include
)

# Link con parser_lib perché logging_lib la utilizza
target_include_directories(logging_lib PUBLIC ../lib/parser_lib/include)

add_library(logging::logging_lib ALIAS logging_lib)