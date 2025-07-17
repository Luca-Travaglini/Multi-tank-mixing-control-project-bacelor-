// lib/rules_lib/src/roules_file.c

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "parser_file.h"
#include "rules_file.h"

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
Heather* find_heater_by_id(ConfigData* config, const char* heater_id) {
    for (int i = 0; i < config->heater_count; i++) {
        if (strcmp(config->heaters[i].id, heater_id) == 0) {
            return &config->heaters[i];
        }
    }
    return NULL;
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
        
        // Parse IF conditions
        if (strncmp(line, "IF ", 3) == 0) {
            int tank_id;
            float threshold;
            char condition[20], action[20], device_id[20];
            
            // Parse LEVEL condition
            if (sscanf(line, "IF LEVEL(%d) < %f THEN OPEN %s", &tank_id, &threshold, device_id) == 3) {
                Tank* tank = find_tank_by_id(config, tank_id);
                Attuator* actuator = find_actuator_by_id(config, device_id);
                
                if (tank && actuator) {
                    if (tank->volume < threshold) {
                        actuator->state = true;  // Open valve/start pump
                        printf("Rule applied: Tank %d level %.2f < %.2f -> Opening %s\n", 
                               tank_id, tank->volume, threshold, device_id);
                        rules_applied++;
                    }
                }
            }
            // Parse CONC condition
            else if (sscanf(line, "IF CONC(%d) > %f THEN START %s", &tank_id, &threshold, device_id) == 3) {
                Tank* tank = find_tank_by_id(config, tank_id);
                Attuator* actuator = find_actuator_by_id(config, device_id);
                
                if (tank && actuator) {
                    if (tank->conc > threshold) {
                        actuator->state = true;  // Start pump
                        printf("Rule applied: Tank %d concentration %.2f > %.2f -> Starting %s\n", 
                               tank_id, tank->conc, threshold, device_id);
                        rules_applied++;
                    }
                }
            }
            // Parse TEMP condition for heaters
            else if (sscanf(line, "IF TEMP(%d) < %f THEN TURN_ON %s", &tank_id, &threshold, device_id) == 3) {
                Tank* tank = find_tank_by_id(config, tank_id);
                Heather* heater = find_heater_by_id(config, device_id);
                
                if (tank && heater) {
                    if (tank->temp < threshold) {
                        heater->state = true;  // Turn on heater
                        printf("Rule applied: Tank %d temperature %.2f < %.2f -> Turning on %s\n", 
                               tank_id, tank->temp, threshold, device_id);
                        rules_applied++;
                    }
                }
            }
        }
    }
    
    fclose(file);
    printf("Total rules applied: %d\n", rules_applied);
    return rules_applied;
}
