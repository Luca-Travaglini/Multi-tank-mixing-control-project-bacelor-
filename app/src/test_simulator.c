#include <stdio.h>
#include "parser_file.h"
#include "simulator.h"
#include "rules_file.h"
#include "../../lib/logging_lib/include/logging_file.h"

int main(){
    
    // Clear the log file at program start
    FILE *log_file = fopen("../../app/output/log.txt", "w");
    if (log_file != NULL) {
        fclose(log_file);
    }else {
        perror("Failed to open the log file");
        return 1;
    }
    
    char filename[256];
    char rules_file_chosed[256];
    int intervallo;
    chose_configuration(&filename[0], &rules_file_chosed[0]);
    ConfigData config;
    read_csv_file_config(&config, filename);

    // Inizialized boolean states
    config.volume_state = false;
    config.temp_state = false;
    config.conc_state1 = false;
    config.conc_state2 = false;

    printf("Inserisci l'intervallo di tempo (in secondi): ");
    scanf("%d", &intervallo);

    for(int i=0;i<intervallo;i++){

        printf("\n");
        printf("Simulazione al secondo %d\n", i+1);
        apply_rules(&config, rules_file_chosed);
        apply_physics(&config);
        log_config_data_interval(&config, i+1);
        
        if (apply_physics(&config) == 1) {
            break;  // Stop simulation if termination condition is met
        }
    }

    return 0;
}



