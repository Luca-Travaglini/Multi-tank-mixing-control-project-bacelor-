# ./lib/parser_lib/CMakeLists.txt

cmake_minimum_required( VERSION 3.10.2 )

project( parser_lib  VERSION 0.9 LANGUAGES C DESCRIPTION "Parser Library and structure of the component." )

add_library( parser_lib STATIC 
    src/parser_file.c src/chose_config.c
)

target_include_directories( parser_lib PUBLIC include )

add_library( parser::parser_lib ALIAS parser_lib )