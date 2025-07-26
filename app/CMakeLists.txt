# ./app/CMakeLists.txt

cmake_minimum_required( VERSION 3.10.2 )

project( Test_app VERSION 1.0 LANGUAGES C DESCRIPTION "Test application for the parser library." )

add_executable( Test_parser_app src/parser_main.c )
add_executable( Test_rules_file src/test_rules_file.c )
add_executable( Test_simulator src/test_simulator.c )
add_executable( Test_logging_file src/logging_main.c )

target_link_libraries( Test_parser_app PRIVATE parser::parser_lib )
target_link_libraries( Test_rules_file PRIVATE parser::parser_lib rules::rules_lib )
target_link_libraries( Test_simulator PRIVATE parser::parser_lib simulator::simulator_lib rules::rules_lib )
target_link_libraries( Test_logging_file PRIVATE logging::logging_lib parser::parser_lib )
