# ./app/CMakeLists.txt

cmake_minimum_required( version 3.10.2 )

project( Test_app VERSION 1.0 LANGUAGES C DESCRIPTION "Test application for the parser library." )

add_executable( Test_parser_app src/parser_main.c )
target_link_libraries( Test_parser_app PRIVATE parser::parser_lib )