# ./lib/simulator_lib/CMakeLists.txt

cmake_minimum_required( VERSION 3.10.2 )

project( simulator_lib VERSION 1.0 LANGUAGES C DESCRIPTION "Simulation library for physics calculations." )

add_library( simulator_lib STATIC 
    src/simulator.c 
)

target_include_directories( simulator_lib 
    PUBLIC 
        include
        ../parser_lib/include 
        ../rules_lib/include 
)

# Link with parser_lib since we depend on it
target_link_libraries( simulator_lib PUBLIC parser_lib )

add_library( simulator::simulator_lib ALIAS simulator_lib )