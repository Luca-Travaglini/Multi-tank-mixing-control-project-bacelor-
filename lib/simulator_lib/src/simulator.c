#include <stdio.h>
#include "parser_file.h"
#include "simulator.h"

static float get_flow_to_tank(ConfigData* config, int tank_id) {
    float flow = 0.0f;
    for (int i = 0; i < config->actuator_count; i++) {
        if (config->actuators[i].to == tank_id && config->actuators[i].state) {
            flow = config->actuators[i].max_flow;
        }
    }
    return flow;
}

static float get_flow_from_tank(ConfigData* config, int tank_id) {
    float flow = 0.0f;
    for (int i = 0; i < config->actuator_count; i++) {
        if (config->actuators[i].from == tank_id && config->actuators[i].state) {
            flow = config->actuators[i].max_flow;
        }
    }
    return flow;
}

void apply_physics(ConfigData* config){
    for(int i=0; i < config->tank_count; i++) {
        Tank* tank = &config->tanks[i];
        float flow_in = get_flow_to_tank(config, i);
        float flow_out = get_flow_from_tank(config, i);
        float V0=tank->volume; // Initial volume

        // Update tank volume based on flow rates
        tank->volume += (flow_in - flow_out) * config->delta_t - config->evap_coeff * V0;

        // Ensure volume does not exceed capacity
        if (tank->volume > tank->capacity) {
            tank->volume = tank->capacity;
        } else if (tank->volume < 0) {
            tank->volume = 0;
        }

        // Update concentration based on flow rates
        float C_in;
        C_in = tank[i-1].conc;
        tank->conc = ((tank->conc * V0) + (C_in * config->delta_t))/tank->volume; // Current concentration in the tank

        // Update temperature based on heaters
        for (int j = 0; j < config->heater_count; j++) {
            Heather* heater = &config->heaters[j];
            if( heater->tank_id == i && heater->state) {
                float heat = heater->power / heater->watt_per_degree;
                tank->temp = ((tank->temp * V0) + (flow_in * tank[i-1].temp * config->delta_t) + (heat * config->delta_t))/tank->volume; // Simplified heat transfer
            }
        }
    }
}





