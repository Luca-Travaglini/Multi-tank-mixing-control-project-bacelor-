# Main CMakeLists.txt

cmake_minimum_required( VERSION 3.10.2 )

project( Final_Project VERSION 1.0 LANGUAGES C DESCRIPTION "Final project with parser and rules libraries." )

if(MSVC)    
    add_compile_options(/W4 /WX)  # Enable warnings as errors for MSVC
else()
    add_compile_options(-Wall -Wextra -pedantic -Werror)  # Enable warnings as errors for GCC/Clang

    # Add profiling support with gprof
    if(CMAKE_BUILD_TYPE STREQUAL "Debug" OR ENABLE_PROFILING)
        add_compile_options(-pg -g)
        add_link_options(-pg)
        message(STATUS "Profiling with gprof enabled")
    endif()

endif()                                   



# Add the library subdirectories
add_subdirectory( lib/parser_lib )
add_subdirectory( lib/rules_lib )
add_subdirectory( lib/simulator_lib )
add_subdirectory( lib/logging_lib )

# Add the application subdirectory  
add_subdirectory( app )

# Add the test subdirectory
add_subdirectory( test )
