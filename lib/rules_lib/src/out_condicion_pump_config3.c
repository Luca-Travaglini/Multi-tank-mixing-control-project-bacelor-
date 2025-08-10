#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "parser_file.h"
#include "rules_file.h"

// Function to update boolean states and check pump activation
void update_bool_states_and_pump(ConfigData* config) {
    // Check if all four boolean states are true
    if (config->temp_state && config->conc_state1 && config->conc_state2 && config->volume_state) {
        // Find and turn on pump P13
        Attuator* pump = find_actuator_by_id(config, "P13");
        if (pump) {
            pump->state = true;
            printf("All boolean states true -> Pump P13 ON\n");
        }
    }else {
        // Find and turn off pump P13
        Attuator* pump = find_actuator_by_id(config, "P13");
        if (pump) {
            pump->state = false;
            //printf("Not all boolean states true -> Pump P13 OFF\n");
        }
    }
}

// Function to process boolean state actions
int process_bool_state_action(ConfigData* config, DataRules* rules) {
    Tank* tank = find_tank_by_id(config, rules->tank_id);
    if (!tank) {
        printf("Tank not found\n");
        return 0;
    }
    
    float tank_value;
    if (strcmp(rules->condition_type, "TEMP") == 0) {
        tank_value = tank->temp;
    } else if (strcmp(rules->condition_type, "CONC") == 0) {
        tank_value = tank->conc;
    } else if (strcmp(rules->condition_type, "LEVEL") == 0) {
        tank_value = tank->volume;
    } else {
        return 0;
    }
    
    bool condition_met = check_condition(tank_value, rules->operator, rules->threshold);
    
    // Update the appropriate boolean state in config
    if (strcmp(rules->device_id, "TEMP_STATE") == 0) {
        config->temp_state = condition_met;
        printf("TEMP_STATE updated to %s (Tank %d %s %.2f %s %.2f)\n", 
               config->temp_state ? "true" : "false", rules->tank_id, rules->condition_type, tank_value, rules->operator, rules->threshold);

    } else if (strcmp(rules->device_id, "CONC_STATE1") == 0) {
        config->conc_state1 = condition_met;
        printf("CONC_STATE1 updated to %s (Tank %d %s %.2f %s %.2f)\n", 
               config->conc_state1 ? "true" : "false", rules->tank_id, rules->condition_type, tank_value, rules->operator, rules->threshold);

    } else if (strcmp(rules->device_id, "CONC_STATE2") == 0) {
        config->conc_state2 = condition_met;
        printf("CONC_STATE2 updated to %s (Tank %d %s %.2f %s %.2f)\n", 
               config->conc_state2 ? "true" : "false", rules->tank_id, rules->condition_type, tank_value, rules->operator, rules->threshold);

    } else if (strcmp(rules->device_id, "VOLUME_STATE") == 0) {
        if(condition_met){
            if(strcmp(rules->action, "START") == 0) config->volume_state = true;
            else if(strcmp(rules->action, "STOP") == 0) config->volume_state = false;
        }
        
        printf("VOLUME_STATE updated to %s (Tank %d %s %.2f %s %.2f)\n", 
               config->volume_state ? "true" : "false", rules->tank_id, rules->condition_type, tank_value, rules->operator, rules->threshold);
               
    } else {
        printf("Unknown device ID: %s\n", rules->device_id);
        return 0;
    }
    
    // Update pump state based on all boolean states
    update_bool_states_and_pump(config);
    
    return condition_met ? 1 : 0;
}