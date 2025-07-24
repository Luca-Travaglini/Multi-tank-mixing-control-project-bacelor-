#include <stdio.h>
#include <unistd.h>
#include "parser_file.h"
#include "logging_file.h"


void log_config_data_interval(ConfigData* config, int interval_seconds) {
    FILE* log_file = fopen("/home/samuele/progetto_finale/assegnamento-finale-team-lss/app/output/log.txt", "a");
    if (!log_file) {
        perror("Impossibile aprire il file di log");
        return;
    }

    //for(int t = 1; t <= interval_seconds; t++) {
        //fprintf(log_file, "Time %ds\n", t);

        for(int i = 0; i < config->tank_count; i++) {
            if(config->tanks[i].id > 0) {
                fprintf(log_file, " TANK %d: V=%.1f L, C=%.2f, T=%.1f °C\n",
                    config->tanks[i].id,
                    config->tanks[i].volume,
                    config->tanks[i].conc,
                    config->tanks[i].temp
                );
            }
        }

        for(int i = 0; i < config->actuator_count; i++) {
            if(config->actuators[i].id[0] == 'V')
                fprintf(log_file, " VALVE %s: %s\n", config->actuators[i].id, config->actuators[i].state ? "OPEN" : "CLOSED");
            else if(config->actuators[i].id[0] == 'P')
                fprintf(log_file, " PUMP %s: %s\n", config->actuators[i].id, config->actuators[i].state ? "ON" : "OFF");
        }

        for(int i = 0; i < config->heater_count; i++) {
            fprintf(log_file, " HEATER%d: %s\n", config->heaters[i].tank_id, config->heaters[i].state ? "ON" : "OFF");
        }

        fprintf(log_file, "\n");
        sleep(1);
    //}

    fclose(log_file);
}