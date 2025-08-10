#include "unity.h"
#include "parser_file.h"
#include "rules_file.h"
#include "simulator.h"
#include "logging_file.h"
#include <string.h>
#include <stdio.h>
#define CYCLE_TEST 60

// Global variables for test configurations
ConfigData config1, config2, config3;
char config1_path[] = "../../app/config_files_and_rules/config1.csv";
char config2_path[] = "../../app/config_files_and_rules/config2.csv";
char config3_path[] = "../../app/config_files_and_rules/config3.csv";
char rules1_path[] = "../../app/config_files_and_rules/rules1.txt";
char rules2_path[] = "../../app/config_files_and_rules/rules2.txt";
char rules3_path[] = "../../app/config_files_and_rules/rules3.txt";

void setUp(void) {
    // Reset configurations before each test
    memset(&config1, 0, sizeof(ConfigData));
    memset(&config2, 0, sizeof(ConfigData));
    memset(&config3, 0, sizeof(ConfigData));
}

void tearDown(void) {
    // Clean up after each test if needed
}

// ==================== PARSER TESTS ====================

void test_config1_parsing(void) {
    int result = read_csv_file_config(&config1, config1_path);
    
    TEST_ASSERT_EQUAL_INT(0, result);
    TEST_ASSERT_EQUAL_INT(3, config1.tank_count);
    TEST_ASSERT_EQUAL_INT(3, config1.actuator_count);
    TEST_ASSERT_EQUAL_INT(1, config1.heater_count);
    
    // Test tank 1 (main tank)
    TEST_ASSERT_EQUAL_INT(1, config1.tanks[0].id);
    TEST_ASSERT_EQUAL_FLOAT(1000.0f, config1.tanks[0].capacity);
    TEST_ASSERT_EQUAL_FLOAT(0.0f, config1.tanks[0].volume);
    TEST_ASSERT_EQUAL_FLOAT(0.0f, config1.tanks[0].conc);
    TEST_ASSERT_EQUAL_FLOAT(20.0f, config1.tanks[0].temp);
    
    // Test global parameters
    TEST_ASSERT_EQUAL_FLOAT(0.001f, config1.evap_coeff);
    TEST_ASSERT_EQUAL_FLOAT(1.0f, config1.delta_t);
    TEST_ASSERT_EQUAL_INT(5000, config1.heaters[0].power);
    TEST_ASSERT_EQUAL_INT(10, config1.heaters[0].watt_per_degree);
}

void test_config2_parsing(void) {
    int result = read_csv_file_config(&config2, config2_path);
    
    TEST_ASSERT_EQUAL_INT(0, result);
    TEST_ASSERT_EQUAL_INT(3, config2.tank_count);
    TEST_ASSERT_EQUAL_INT(3, config2.actuator_count);
    TEST_ASSERT_EQUAL_INT(1, config2.heater_count);
    
    // Test main tank
    TEST_ASSERT_EQUAL_INT(1, config2.tanks[0].id);
    TEST_ASSERT_EQUAL_FLOAT(1000.0f, config2.tanks[0].capacity);
    TEST_ASSERT_EQUAL_FLOAT(200.0f, config2.tanks[0].volume);
    TEST_ASSERT_EQUAL_FLOAT(0.7f, config2.tanks[0].conc);
    TEST_ASSERT_EQUAL_FLOAT(28.0f, config2.tanks[0].temp);

    // Test global parameters
    TEST_ASSERT_EQUAL_FLOAT(0.001f, config2.evap_coeff);
    TEST_ASSERT_EQUAL_FLOAT(1.0f, config2.delta_t);
    TEST_ASSERT_EQUAL_INT(5000, config2.heaters[0].power);
    TEST_ASSERT_EQUAL_INT(10, config2.heaters[0].watt_per_degree);
}

void test_config3_parsing(void) {
    int result = read_csv_file_config(&config3, config3_path);
    
    TEST_ASSERT_EQUAL_INT(0, result);
    TEST_ASSERT_EQUAL_INT(4, config3.tank_count);
    TEST_ASSERT_EQUAL_INT(3, config3.actuator_count);
    TEST_ASSERT_EQUAL_INT(1, config3.heater_count);
    
    // Test main tank
    TEST_ASSERT_EQUAL_INT(1, config3.tanks[0].id);
    TEST_ASSERT_EQUAL_FLOAT(40.0f, config3.tanks[0].volume);
    TEST_ASSERT_EQUAL_FLOAT(0.45f, config3.tanks[0].conc);
    TEST_ASSERT_EQUAL_FLOAT(17.5f, config3.tanks[0].temp);

    // Test global parameters
    TEST_ASSERT_EQUAL_FLOAT(0.001f, config3.evap_coeff);
    TEST_ASSERT_EQUAL_FLOAT(1.0f, config3.delta_t);
    TEST_ASSERT_EQUAL_INT(5000, config3.heaters[0].power);
    TEST_ASSERT_EQUAL_INT(10, config3.heaters[0].watt_per_degree);
}

// ==================== RULES LIBRARY TESTS ====================

void test_condition_checking(void) {
    // Test greater than condition
    TEST_ASSERT_TRUE(check_condition(100.0f, ">", 50.0f));
    TEST_ASSERT_FALSE(check_condition(30.0f, ">", 50.0f));
    
    // Test less than condition
    TEST_ASSERT_TRUE(check_condition(30.0f, "<", 50.0f));
    TEST_ASSERT_FALSE(check_condition(100.0f, "<", 50.0f));
}

void test_find_functions(void) {
    read_csv_file_config(&config1, config1_path);
    
    // Test finding tank by ID
    Tank* tank = find_tank_by_id(&config1, 1);
    TEST_ASSERT_NOT_NULL(tank);
    TEST_ASSERT_EQUAL_INT(1, tank->id);
    
    Tank* null_tank = find_tank_by_id(&config1, 999);
    TEST_ASSERT_NULL(null_tank);
    
    // Test finding actuator by ID
    Attuator* actuator = find_actuator_by_id(&config1, "P10");
    TEST_ASSERT_NOT_NULL(actuator);
    TEST_ASSERT_EQUAL_STRING("P10", actuator->id);
    
    // Test finding heater by ID
    Heater* heater = find_heater_by_id(&config1, "H1");
    TEST_ASSERT_NOT_NULL(heater);
    TEST_ASSERT_EQUAL_STRING("H1", heater->id);
}

void test_config1_rules_application(void) {
    read_csv_file_config(&config1, config1_path);
    
    // Set tank 1 to high level (>900) to trigger pump start
    config1.tanks[0].volume = 950.0f;
    
    int rules_applied = apply_rules(&config1, rules1_path);
    TEST_ASSERT(rules_applied > 0);
    
    // Check that pump P10 is started
    Attuator* pump = find_actuator_by_id(&config1, "P10");
    TEST_ASSERT_NOT_NULL(pump);
    TEST_ASSERT_TRUE(pump->state);
}

void test_config2_temperature_control(void) {
    read_csv_file_config(&config2, config2_path);
    
    // Set temperature below threshold (< 31) to trigger heater
    config2.tanks[0].temp = 25.0f;
    
    int rules_applied = apply_rules(&config2, rules2_path);
    TEST_ASSERT(rules_applied > 0);
    
    // Check that heater H1 is turned on
    Heater* heater = find_heater_by_id(&config2, "H1");
    TEST_ASSERT_NOT_NULL(heater);
    TEST_ASSERT_TRUE(heater->state);
}

void test_config3_boolean_states(void) {
    read_csv_file_config(&config3, config3_path);
    
    // Set conditions to trigger boolean states
    config3.tanks[0].temp = 40.0f;     // > 35 -> TEMP_STATE true
    config3.tanks[0].conc = 0.4f;      // > 0.3 < 0.5 -> CONC_STATE1 true CONC_STATE2 true
    config3.tanks[0].volume = 600.0f;  // > 500 -> VOLUME_STATE true 
    
    apply_rules(&config3, rules3_path);

    // Check that pump P13 is started
    Attuator* pump = find_actuator_by_id(&config3, "P13");
    TEST_ASSERT_NOT_NULL(pump);
    TEST_ASSERT_TRUE(pump->state);
    
    // Check boolean states are updated
    TEST_ASSERT_TRUE(config3.temp_state);
    TEST_ASSERT_TRUE(config3.conc_state1);
    TEST_ASSERT_TRUE(config3.volume_state);
    TEST_ASSERT_TRUE(config3.conc_state2);
    TEST_ASSERT_TRUE(config3.actuators[2].state);
}

// ==================== SIMULATOR TESTS ====================

void test_simulator_physics_volume_change(void) {
    read_csv_file_config(&config1, config1_path);
    
    // Set initial conditions
    config1.tanks[0].volume = 100.0f;
    float initial_volume = config1.tanks[0].volume;
    
    // Open valve V11 to simulate flow
    Attuator* valve = find_actuator_by_id(&config1, "V11");
    valve->state = true;
    
    apply_physics(&config1);
    
    // Volume should increase due to flow
    TEST_ASSERT(config1.tanks[0].volume > initial_volume);
}

void test_simulator_concentration_mixing(void) {
    read_csv_file_config(&config1, config1_path);
    
    // Set initial conditions for mixing test
    config1.tanks[0].volume = 100.0f;
    config1.tanks[0].conc = 0.1f;
    
    // Open valve from high concentration source
    Attuator* valve = find_actuator_by_id(&config1, "V21");
    valve->state = true;
    
    apply_physics(&config1);
    
    // Concentration should change due to mixing
    TEST_ASSERT(0.1f < config1.tanks[0].conc);
}

void test_simulator_temperature_heating(void) {
    read_csv_file_config(&config2, config2_path);
    
    config2.tanks[0].temp = 20.0f; // Initial temperature
    float initial_temp = config2.tanks[0].temp;
    
    // Turn on heater
    Heater* heater = find_heater_by_id(&config2, "H1");
    heater->state = true;
    
    apply_physics(&config2);
    
    // Temperature should increase
    TEST_ASSERT(config2.tanks[0].temp > initial_temp);
}


// ==================== INTEGRATION TESTS ====================

void test_complete_scenario_config1(void) {
    read_csv_file_config(&config1, config1_path);
    
    // Simulate a complete scenario: fill tank and test rules
    for (int i = 0; i < CYCLE_TEST; i++) {
        apply_rules(&config1, rules1_path);
        apply_physics(&config1);
    }
    
    // Tank should have some volume after simulation
    TEST_ASSERT(config1.tanks[0].conc > 0.4f);
    TEST_ASSERT(config1.tanks[0].conc < 0.5f)
}

void test_complete_scenario_config2(void) {
    read_csv_file_config(&config2, config2_path);
    
    // Test temperature control scenario
    for (int i = 0; i < CYCLE_TEST; i++) {
        apply_rules(&config2, rules2_path);
        apply_physics(&config2);
    }
    
    // Temperature should be controlled within range
    TEST_ASSERT(config2.tanks[0].temp > 30.0f);
    TEST_ASSERT(config2.tanks[0].temp < 35.0f);
}

void test_complete_scenario_config3(void) {
    read_csv_file_config(&config3, config3_path);
    
    // Test FSM scenario with boolean states
    for (int i = 0; i < CYCLE_TEST; i++) {
        apply_rules(&config3, rules3_path);
        apply_physics(&config3);
    }
    
    // System should maintain stability

    TEST_ASSERT(config3.tanks[3].volume > 0.0f);
    TEST_ASSERT(config3.tanks[3].volume < 500.0f);
    TEST_ASSERT(config3.tanks[3].temp > 35.0f);
    TEST_ASSERT(config3.tanks[3].conc > 0.3f && config3.tanks[3].conc < 0.5f);
}

// ==================== LOGGING TESTS ====================

void test_logging_functionality(void) {
    ConfigData test_config;
    read_csv_file_config(&test_config, config1_path);
    
    // Log the current state
    log_config_data_interval(&test_config, 1);
    
    // Check if log file was created and contains expected data
    FILE* log_file = fopen("../../app/output/log.txt", "r");
    TEST_ASSERT_NOT_NULL(log_file);
    
    char buffer[256];
    fgets(buffer, sizeof(buffer), log_file);
    TEST_ASSERT(strstr(buffer, "Time = 1s") != NULL);
    
    fclose(log_file);
}

// ==================== ERROR HANDLING TESTS ====================

void test_boundary_conditions1_volume(void) {
    // Test boundary conditions for tank capacity
    ConfigData test_config;
    read_csv_file_config(&test_config, config1_path);
    
    // Set tank volume to maximum capacity
    test_config.tanks[0].volume = test_config.tanks[0].capacity;

    // Apply physics and check for overflow handling
    for(int i = 0; i < CYCLE_TEST; i++) {
        apply_rules(&test_config, rules1_path);
        apply_physics(&test_config);
    }

    // Volume should not exceed capacity
    TEST_ASSERT(test_config.tanks[0].capacity >= test_config.tanks[0].volume);
}

void test_boundary_conditions1_conc(void){
    // Test boundary conditions for concentration limits
    ConfigData test_config;
    read_csv_file_config(&test_config, config1_path);
    
    // Set concentration to extreme value
    test_config.tanks[0].conc = 1.0f;

    for(int i = 0; i < CYCLE_TEST; i++) {
        apply_rules(&test_config, rules1_path);
        apply_physics(&test_config);
    }

    // Concentration should not exceed a defined maximum
    TEST_ASSERT(test_config.tanks[0].conc <= 0.5f);
    TEST_ASSERT(test_config.tanks[0].conc >= 0.4f);
}

void test_boundary_conditions2(void) {
    // Test boundary conditions for temperature limits
    ConfigData test_config;
    read_csv_file_config(&test_config, config2_path);
    
    // Set temperature to extreme value
    test_config.tanks[0].temp = 50.0f; // Beyond normal operating range
    
    // Apply physics and check for temperature handling
    for (int i = 0; i < CYCLE_TEST; i++) {
        apply_rules(&test_config, rules2_path);
        apply_physics(&test_config);
    }
    
    // Temperature should not exceed a defined maximum
    TEST_ASSERT(test_config.tanks[0].temp <= 35.0f);
    TEST_ASSERT(test_config.tanks[0].temp >= 30.0f); // Ensure it doesn't go below minimum
}

void test_boundary_conditions3(void) {
    // Test boundary conditions for concentration limits
    ConfigData test_config;
    read_csv_file_config(&test_config, config3_path);
    
    // Set volume to extreme value
    test_config.tanks[3].volume = 510.0f;

    // Apply physics and check for volume handling
    apply_rules(&test_config, rules3_path);
    int result = apply_physics(&test_config);

    TEST_ASSERT(result == 1);
}

// ==================== MAIN TEST RUNNER ====================

int main(void) {
    UNITY_BEGIN();
    
    // Parser tests
    RUN_TEST(test_config1_parsing);
    RUN_TEST(test_config2_parsing);
    RUN_TEST(test_config3_parsing);
    
    // Rules library tests
    RUN_TEST(test_condition_checking);
    RUN_TEST(test_find_functions);
    RUN_TEST(test_config1_rules_application);
    RUN_TEST(test_config2_temperature_control);
    RUN_TEST(test_config3_boolean_states);
    
    // Simulator tests
    RUN_TEST(test_simulator_physics_volume_change);
    RUN_TEST(test_simulator_concentration_mixing);
    RUN_TEST(test_simulator_temperature_heating);
    
    // Integration tests
    RUN_TEST(test_complete_scenario_config1);
    RUN_TEST(test_complete_scenario_config2);
    RUN_TEST(test_complete_scenario_config3);

    // Logging tests
    RUN_TEST(test_logging_functionality);
    
    // Error handling tests
    RUN_TEST(test_boundary_conditions1_volume);
    RUN_TEST(test_boundary_conditions1_conc);
    RUN_TEST(test_boundary_conditions2);
    RUN_TEST(test_boundary_conditions3);

    return UNITY_END();
}