#include <stdio.h>
#include "parser_file.h"
#include "logging_file.h"

int main() {
    int intervallo;

    printf("Inserisci l'intervallo di tempo (in secondi): ");
    scanf("%d", &intervallo);

    // Configurazione di esempio
    ConfigData config;
    config.tank_count = 2;
    config.tanks[0].id = 1;
    config.tanks[0].volume = 45.0;
    config.tanks[0].conc = 0.25;
    config.tanks[0].temp = 26.3;

    config.tanks[1].id = -2;
    config.tanks[1].volume = 55.0;
    config.tanks[1].conc = 0.48;
    config.tanks[1].temp = 29.7;

    config.actuator_count = 2;
    snprintf(config.actuators[0].id, MAX_ID_LENGTH, "V12");
    config.actuators[0].state = 1;
    snprintf(config.actuators[1].id, MAX_ID_LENGTH, "P21");
    config.actuators[1].state = 0;

    config.heater_count = 1;
    config.heaters[0].tank_id = 2;
    config.heaters[0].state = 1;

    log_config_data_interval(&config, intervallo);

    printf("Log scritto in app/output/log.txt\n");


}