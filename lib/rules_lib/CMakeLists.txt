# ./lib/rules_lib/CMakeLists.txt

cmake_minimum_required( VERSION 3.10.2 )

project( rules_lib VERSION 1.0 LANGUAGES C DESCRIPTION "Rules parsing and evaluation library." )

add_library( rules_lib STATIC 
    src/rules_file.c src/out_condicion_pump_config3.c
)

target_include_directories( rules_lib 
    PUBLIC 
        include
        ../parser_lib/include
)

# Link with parser_lib since we depend on it
target_link_libraries( rules_lib PUBLIC parser_lib )

add_library( rules::rules_lib ALIAS rules_lib )