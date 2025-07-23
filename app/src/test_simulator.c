#include <stdio.h>
#include "parser_file.h"
#include  "simulator.h"
#include  "rules_file.h"

int main(){
    char filename[256];
    chose_configuration(&filename[0]);
    ConfigData config;
    read_csv_file_config(&config, filename);

    const char* rules_file = "/home/sebastiano/LII/Progetto_Finale/assegnamento-finale-team-lss/app/config_files_and_rules/rules1.txt";
    apply_rules(&config, rules_file);
    
for(int i=0; i<3; i++) {
    apply_physics(&config);
    print_config_data(&config); 
}
}
        
    

