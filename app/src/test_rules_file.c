// app/src/test_rules_file.c

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>  

#include "parser_file.h"
#include "rules_file.h"

void initializing_boolean_variable( ConfigData *config) {

    // Initialize all actuators and heaters to false state
    for (int i = 0; i < config->actuator_count; i++) {
        config->actuators[i].state = false;
    }
    for (int i = 0; i < config->heater_count; i++) {
        config->heaters[i].state = false;
    }
}


int main(){
    
    printf("Testing rules_file ...\n\n");
    
    // List available configuration files
    list_available_config_files("../config_files_and_rules");
    
    // Prompt user for filename
    char filename[256];
    int choice;
    
    printf("Enter configuration choice (1-3): ");
    
    // Read choice directly as integer
    if (scanf("%d", &choice) == 1) {
        // Check if user entered a valid number 1, 2, or 3
        if (choice == 1) {
            strcpy(filename, "/home/lucat/progetto_finale_LII_Team_LSS/assegnamento-finale-team-lss/app/config_files_and_rules/config1.csv");
        } else if (choice == 2) {
            strcpy(filename, "/home/lucat/progetto_finale_LII_Team_LSS/assegnamento-finale-team-lss/app/config_files_and_rules/config2.csv");
        } else if (choice == 3) {
            strcpy(filename, "/home/lucat/progetto_finale_LII_Team_LSS/assegnamento-finale-team-lss/app/config_files_and_rules/config3.csv");
        } else {
            printf("Error: Invalid choice! Please enter 1, 2, or 3.\n");
            return 1;
        }
    } else {
        printf("Error: Please enter a valid number!\n");
        return 1;
    }
    
    // Create a ConfigData structure to hold parsed data
    ConfigData config;
    
    // Read and parse the CSV file
    int result = read_csv_file_config(&config, filename);
    
    if (result == 0) {
        printf("CSV file '%s' parsed successfully!\n", filename);
        
        // Display all parsed data using the existing function
        print_config_data(&config);
        
    } else {
        printf("Error: Could not read CSV file '%s'!\n", filename);
        return 1;
    }
    
    // Initializing the structure's boolean variable false
    initializing_boolean_variable(&config);

    // Apply rules from the rules_file.c 
    const char* rules_file = "/home/lucat/progetto_finale_LII_Team_LSS/assegnamento-finale-team-lss/app/config_files_and_rules/rules1.txt";
    apply_rules(&config, rules_file);

    return 0;
   
}