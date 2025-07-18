// app/src/test_rules_file.c

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>  

#include "parser_file.h"
#include "rules_file.h"



int main(){
    
    printf("Testing rules_file ...\n\n");
    
    
    // Prompt user for filename
    char filename[256];
    chose_configuration(&filename[0]);
   
    if (filename[0] == '\0') {
        printf("Error: No valid filename provided!\n");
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
    

    // Apply rules from the rules_file.c 
    const char* rules_file = "/home/lucat/progetto_finale_LII_Team_LSS/assegnamento-finale-team-lss/app/config_files_and_rules/rules1.txt";
    apply_rules(&config, rules_file);

    return 0;
   
}