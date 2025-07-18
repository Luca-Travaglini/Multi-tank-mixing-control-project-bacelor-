#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#include "../include/parser_file.h"

void chose_configuration(char* filename) {
    // List available configuration files
    list_available_config_files("../config_files_and_rules");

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
            filename[0] = '\0';  // Set empty string for error
        }
    } else {
        printf("Error: Please enter a valid number!\n");
        filename[0] = '\0';  // Set empty string for error
    }
}