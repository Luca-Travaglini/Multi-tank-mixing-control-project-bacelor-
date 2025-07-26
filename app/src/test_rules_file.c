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
    char config_file_chosed[256];
    char rules_file_chosed[256];
    chose_configuration(&config_file_chosed[0], &rules_file_chosed[0]);
   
    if (config_file_chosed[0] == '\0') {
        printf("Error: No valid filename provided!\n");
        return 1;
    }
    
    // Create a ConfigData structure to hold parsed data
    ConfigData config;
    
    // Read and parse the CSV file
    int result = read_csv_file_config(&config, config_file_chosed);
    
    if (result == 0) {
        printf("CSV file '%s' parsed successfully!\n", config_file_chosed);
        
        // Display all parsed data using the existing function
        print_config_data(&config);
        
    } else {
        printf("Error: Could not read CSV file '%s'!\n", config_file_chosed);
        return 1;
    }
    
    // Apply rules from the specified rules file
    apply_rules(&config, rules_file_chosed);

    return 0;
   
}