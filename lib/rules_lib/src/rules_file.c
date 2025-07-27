// lib/rules_lib/src/rules_file.c

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "parser_file.h"
#include "rules_file.h"

// Simple function to check condition based on operator (only > and <)
bool check_condition(float tank_value, const char* operator, float threshold) {
    if (strcmp(operator, "<") == 0) {
        return tank_value < threshold;
    } else if (strcmp(operator, ">") == 0) {
        return tank_value > threshold;
    }
    return false;
}

// Function to find tank by ID
Tank* find_tank_by_id(ConfigData* config, int tank_id) {
    for (int i = 0; i < config->tank_count; i++) {
        if (config->tanks[i].id == tank_id) {
            return &config->tanks[i];
        }
    }
    return NULL;
}

// Function to find actuator by ID
Attuator* find_actuator_by_id(ConfigData* config, const char* actuator_id) {
    for (int i = 0; i < config->actuator_count; i++) {
        if (strcmp(config->actuators[i].id, actuator_id) == 0) {
            return &config->actuators[i];
        }
    }
    return NULL;
}

// Function to find heater by ID
Heater* find_heater_by_id(ConfigData* config, const char* heater_id) {
    for (int i = 0; i < config->heater_count; i++) {
        if (strcmp(config->heaters[i].id, heater_id) == 0) {
            return &config->heaters[i];
        }
    }
    return NULL;
}

// Process LEVEL conditions
int process_level_condition(ConfigData* config, DataRules* rules) {
    Tank* tank = find_tank_by_id(config, rules->tank_id);
    if (!tank) {
        printf("tank don't found\n");
        return 0;
    }
    
    // Check if this is a boolean state action
    if (strncmp(rules->device_id, "VOLUME_STATE", 12) == 0 ) {
        return process_bool_state_action(config, rules);
    }

    // LEVEL conditions don't use boolean states - only direct actuator control
    if (check_condition(tank->volume, rules->operator, rules->threshold)) {
        Attuator* actuator = find_actuator_by_id(config, rules->device_id);
        if (actuator) {
            if (strcmp(rules->action, "OPEN") == 0 || strcmp(rules->action, "START") == 0) {
                actuator->state = true;
            } else if (strcmp(rules->action, "CLOSE") == 0 || strcmp(rules->action, "STOP") == 0) {
                actuator->state = false;
            }
            printf("Rule applied: Tank %d level %.2f %s %.2f -> %s %s\n", 
                   rules->tank_id, tank->volume, rules->operator, rules->threshold, rules->action, rules->device_id);
            return 1;
        }
    }
    return 0;
}

// Process CONC conditions
int process_conc_condition(ConfigData* config, DataRules* rules) {
    Tank* tank = find_tank_by_id(config, rules->tank_id);
    if (!tank) {
        printf("tank don't found\n");
        return 0;
    }
    
    // Check if this is a boolean state action
    if (strncmp(rules->device_id, "CONC_STATE", 10) == 0) {
        return process_bool_state_action(config, rules);
    }

    if (check_condition(tank->conc, rules->operator, rules->threshold) && config->actuators[2].state == false) {
        Attuator* actuator = find_actuator_by_id(config, rules->device_id);
        if (actuator) {
            if (strcmp(rules->action, "OPEN") == 0 || strcmp(rules->action, "START") == 0) {
                actuator->state = true;
            } else if (strcmp(rules->action, "CLOSE") == 0 || strcmp(rules->action, "STOP") == 0) {
                actuator->state = false;
            }
            printf("Rule applied: Tank %d concentration %.2f %s %.2f -> %s %s\n", 
                   rules->tank_id, tank->conc, rules->operator, rules->threshold, rules->action, rules->device_id);
            return 1;
        }
    }
    return 0;
}

// Process TEMP conditions
int process_temp_condition(ConfigData* config, DataRules* rules) {
    Tank* tank = find_tank_by_id(config, rules->tank_id);
    if (!tank) {
        printf("tank don't found\n");
        return 0;
    }
    
    // Check if this is a boolean state action
    if (strncmp(rules->device_id, "TEMP_STATE", 10) == 0) {
        return process_bool_state_action(config, rules);
    }
    
    if (check_condition(tank->temp, rules->operator, rules->threshold)) {
        Heater* heater = find_heater_by_id(config, rules->device_id);
        if (heater) {
            if (strcmp(rules->action, "TURN_ON") == 0) {
                heater->state = true;
            } else if (strcmp(rules->action, "TURN_OFF") == 0) {
                heater->state = false;
            }
            printf("Rule applied: Tank %d temperature %.2f %s %.2f -> %s %s\n", 
                   rules->tank_id, tank->temp, rules->operator, rules->threshold, rules->action, rules->device_id);
            return 1;
        }
    }
    return 0;
}

// Main function to read rules and apply conditions
int apply_rules(ConfigData* config, const char* rules_file) {
    FILE* file = fopen(rules_file, "r");
    if (!file) {
        printf("Error: Cannot open rules file %s\n", rules_file);
        return -1;
    }
    
    char line[256];
    int rules_applied = 0;
    
    while (fgets(line, sizeof(line), file)) {
        // Remove newline character
        line[strcspn(line, "\n")] = 0;
        
        // Skip empty lines and comments
        if (strlen(line) == 0 || line[0] == '#') continue;
        
        // Parse IF conditions
        if (strncmp(line, "IF ", 3) == 0) {
            DataRules rule;
            char condition_type[10], operator[5], action[20], device_id[20];
            
            // Parse rule format: IF CONDITION(tank_id) OPERATOR threshold THEN ACTION device_id
            if (sscanf(line, "IF %[^(](%d) %s %f THEN %s %s", 
                       condition_type, &rule.tank_id, operator, &rule.threshold, action, device_id) == 6) {
                
                // Copy parsed strings to the struct
                rule.operator = strdup(operator);
                strcpy((char*)rule.action, action);
                strcpy((char*)rule.device_id, device_id);
                strcpy((char*)rule.condition_type, condition_type);
                
                // Process different condition types
                if (strcmp(condition_type, "LEVEL") == 0) {
                    rules_applied += process_level_condition(config, &rule);
                } else if (strcmp(condition_type, "CONC") == 0) {
                    rules_applied += process_conc_condition(config, &rule);
                } else if (strcmp(condition_type, "TEMP") == 0) {
                    rules_applied += process_temp_condition(config, &rule);
                } else {
                    printf("Warning: Unknown condition type '%s' in rule: %s\n", condition_type, line);
                }
                
                // Free the dynamically allocated operator string
                free((void*)rule.operator);
            } else {
                printf("Warning: Could not parse rule: %s\n", line);
            }
        }
    }
    
    fclose(file);
    printf("Total rules applied: %d\n", rules_applied);
    return rules_applied;
}
