#include <stdio.h>
#include "parser_file.h"
#include "simulator.h"
#include "rules_file.h"

int main(){
    char filename[256];
    char rules_file_chosed[256];
    chose_configuration(&filename[0], &rules_file_chosed[0]);
    ConfigData config;
    read_csv_file_config(&config, filename);
    
    
    apply_rules(&config, rules_file_chosed);
    apply_physics(&config);
    print_config_data(&config); 
    
    return 0;
}
        
    

