#include <stdio.h>
#include "parser_file.h"
#include "simulator.h"
#include "rules_file.h"
#include "../../lib/logging_lib/include/logging_file.h"

int main(){
    char filename[256];
    char rules_file_chosed[256];
    int intervallo;
    chose_configuration(&filename[0], &rules_file_chosed[0]);
    ConfigData config;
    read_csv_file_config(&config, filename);
    
    printf("Inserisci l'intervallo di tempo (in secondi): ");
    scanf("%d", &intervallo);

    for(int i=0;i<intervallo;i++){
        
        apply_rules(&config, rules_file_chosed);
        apply_physics(&config);
        log_config_data_interval(&config);
    }


    return 0;
}
        
    

