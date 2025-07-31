# ./test/CMakeLists.txt

cmake_minimum_required(VERSION 3.10.2)

project(test_suite VERSION 1.0 LANGUAGES C DESCRIPTION "Test suite for the final project.")

# Add the external Unity testing framework
add_subdirectory(../external external)

# Create test executable
add_executable(test_suite
    src/test.c
)

# Include directories for all required headers
target_include_directories(test_suite
    PRIVATE
        ../lib/parser_lib/include
        ../lib/rules_lib/include
        ../lib/simulator_lib/include
        ../lib/logging_lib/include
        ../external/src
)

# Link with all required libraries
target_link_libraries(test_suite
    PRIVATE
        parser_lib
        rules_lib
        simulator_lib
        logging_lib
        Unity
)

# Enable testing
enable_testing()

# Add test to CTest
add_test(
    NAME run_all_tests
    COMMAND test_suite
    WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
)

# Set test properties
set_tests_properties(run_all_tests PROPERTIES
    TIMEOUT 60
    PASS_REGULAR_EXPRESSION "PASS"
    FAIL_REGULAR_EXPRESSION "FAIL"
)
