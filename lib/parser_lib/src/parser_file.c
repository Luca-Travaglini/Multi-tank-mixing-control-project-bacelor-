#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#include "../include/parser_file.h"

void initializing_boolean_variable( ConfigData *config) {

    // Initialize all actuators and heaters to false state
    for (int i = 0; i < config->actuator_count; i++) {
        config->actuators[i].state = false;
    }
    for (int i = 0; i < config->heater_count; i++) {
        config->heaters[i].state = false;
    }
    config->volume_state = false;
    config->temp_state = false;
    config->conc_state1 = false;
    config->conc_state2 = false;

}


int read_csv_file_config(ConfigData* config, const char* filename) {
    // Add debugging information
    printf("Attempting to open file: %s\n", filename);
    
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        // More detailed error reporting
        perror("fopen failed");
        printf("Error: Could not open %s file\n", filename);
        printf("Current working directory can be checked with: pwd\n");
        return -1;  // Return error code
    }
    else {
        printf("File opened successfully: %s\n", filename);
    } 
    
    char line[256];
    
    // Initialize counters
    config->tank_count = 0;
    config->actuator_count = 0;
    config->heater_count = 0;
    config->evap_coeff = 0.0;
    config->delta_t = 0.0;


    while (fgets(line, sizeof(line), file)) {
        // Remove newline character
        line[strcspn(line, "\n")] = 0;

        // Skip empty lines and comments
        if (strlen(line) == 0 || line[0] == '#') continue;
        
        // Parse TANK lines
        if (strncmp(line, "TANK", 4) == 0) {
            int id;
            float capacity, volume, conc, temp;
            
            // Parse the tank line: TANK,ID=1,CAPACITY=100,VOLUME=50,CONC=0.2,TEMP=25
            if (sscanf(line, "TANK,ID=%d,CAPACITY=%f,VOLUME=%f,CONC=%f,TEMP=%f", 
                      &id, &capacity, &volume, &conc, &temp) == 5) {
                config->tanks[config->tank_count].id = id;
                config->tanks[config->tank_count].capacity = capacity;
                config->tanks[config->tank_count].volume = volume;
                config->tanks[config->tank_count].conc = conc;
                config->tanks[config->tank_count].temp = temp;
                config->tank_count++;
            }
        }
        // Parse VALVE and PUMP lines
        else if (strncmp(line, "VALVE", 5) == 0 || strncmp(line, "PUMP", 4) == 0) {
            char id[MAX_ID_LENGTH];
            int from, to, max_flow;
            
            // Parse valve: VALVE,ID=V12,FROM=1,TO=2,MAX_FLOW=5
            // Parse pump: PUMP,ID=P21,FROM=2,TO=1,MAX_FLOW=3
            if (sscanf(line, "%*[^,],ID=%[^,],FROM=%d,TO=%d,MAX_FLOW=%d", 
                      id, &from, &to, &max_flow) == 4) {
                strcpy(config->actuators[config->actuator_count].id, id);
                config->actuators[config->actuator_count].from = from;
                config->actuators[config->actuator_count].to = to;
                config->actuators[config->actuator_count].max_flow = max_flow;
                config->actuator_count++;
            }
        }
        // Parse HEATER lines
        else if (strncmp(line, "HEATER", 6) == 0) {
            char id[MAX_ID_LENGTH];
            int tank_id, power, watt_per_degree;
            
            // Parse heater: HEATER,ID=H2,TANK=2,POWER=200,WATT_PER_DEGREE=10
            if (sscanf(line, "HEATER,ID=%[^,],TANK=%d,POWER=%d,WATT_PER_DEGREE=%d", 
                      id, &tank_id, &power, &watt_per_degree) == 4) {
                strcpy(config->heaters[config->heater_count].id, id);
                config->heaters[config->heater_count].tank_id = tank_id;
                config->heaters[config->heater_count].power = power;
                config->heaters[config->heater_count].watt_per_degree = watt_per_degree;
                config->heater_count++;
            }
        }
        // Parse EVAP_COEFF
        else if (strncmp(line, "EVAP_COEFF", 10) == 0) {
            sscanf(line, "EVAP_COEFF=%f", &config->evap_coeff);
        }
        // Parse DELTA_T
        else if (strncmp(line, "DELTA_T", 7) == 0) {
            sscanf(line, "DELTA_T=%f", &config->delta_t);
        }
    }
    
    fclose(file);
    
    // Initializing the structure's boolean variable false
    initializing_boolean_variable(config);

    // Print summary of parsed data
    printf("Parsed %d tanks, %d actuators, %d heaters\n", 
           config->tank_count, config->actuator_count, config->heater_count);
    printf("EVAP_COEFF: %f, DELTA_T: %f\n", config->evap_coeff, config->delta_t);
    
    return 0;  // Success
}

void print_config_data(ConfigData* config) {
    printf("\n=== CONFIGURATION DATA ===\n");
    
    // Print global configuration parameters
    printf("\n--- Global Parameters ---\n");
    printf("EVAP_COEFF: %.6f\n", config->evap_coeff);
    printf("DELTA_T: %.1f\n", config->delta_t);
    
    // Print tanks
    printf("\n--- Tanks (%d total) ---\n", config->tank_count);
    for (int i = 0; i < config->tank_count; i++) {
        printf("Tank[%d]:\n", i);
        printf("  ID: %d\n", config->tanks[i].id);
        printf("  CAPACITY: %.1f\n", config->tanks[i].capacity);
        printf("  VOLUME: %.1f\n", config->tanks[i].volume);
        printf("  CONC: %.3f\n", config->tanks[i].conc);
        printf("  TEMP: %.1f\n", config->tanks[i].temp);
        printf("\n");
    }
    
    // Print actuators (valves and pumps)
    printf("--- Actuators (%d total) ---\n", config->actuator_count);
    for (int i = 0; i < config->actuator_count; i++) {
        printf("Actuator[%d]:\n", i);
        printf("  ID: %s\n", config->actuators[i].id);
        printf("  FROM: %d\n", config->actuators[i].from);
        printf("  TO: %d\n", config->actuators[i].to);
        printf("  MAX_FLOW: %d\n", config->actuators[i].max_flow);
        printf("\n");
    }
    
    // Print heaters
    printf("--- Heaters (%d total) ---\n", config->heater_count);
    for (int i = 0; i < config->heater_count; i++) {
        printf("Heater[%d]:\n", i);
        printf("  ID: %s\n", config->heaters[i].id);
        printf("  TANK: %d\n", config->heaters[i].tank_id);
        printf("  POWER: %d\n", config->heaters[i].power);
        printf("  WATT_PER_DEGREE: %d\n", config->heaters[i].watt_per_degree);
        printf("\n");
    }
    
    printf("=== END CONFIGURATION ===\n\n");
}

void list_available_config_files(const char* directory) {
    printf("Available CSV configuration files:\n");
    printf("  1. %s/config1.csv\n", directory);
    printf("  2. %s/config2.csv\n", directory);
    printf("  3. %s/config3.csv\n", directory);
    printf("\n");
}

