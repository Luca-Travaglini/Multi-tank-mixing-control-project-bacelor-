#include <stdio.h>
#include "parser_file.h"
#include "simulator.h"
#include "rules_file.h"


void get_input_data (ConfigData* config, int j, int tank_id, float* flow_in, float* temp_in, float* conc_in){
   
    if (config->actuators[j].state && config->actuators[j].to == tank_id){

        Tank* tank = find_tank_by_id(config, config->actuators[j].from);
        *temp_in = tank->temp;
        *conc_in = tank->conc;
        *flow_in = config->actuators[j].max_flow;
        }
   
}

float get_flow_out(ConfigData* config, int tank_id){
    float flow_out = 0.0f;
    for(int i = 0; i < config->actuator_count; i++){
        if(config->actuators[i].state && config->actuators[i].from == tank_id){
            // Get the flow out from the actuator
            flow_out = config->actuators[i].max_flow;
        }
    }
    return flow_out;
}

float update_volume (ConfigData* config, float V0, float* flow_in, float flow_out) {
    float total_flow_in = 0.0f;
    for (int i = 0; i < config->actuator_count; i++){
        total_flow_in += flow_in[i];
    }
    float new_volume = V0 + (total_flow_in - flow_out) * config->delta_t - (config->evap_coeff * V0);
    return new_volume;
}

float update_conc (ConfigData* config, float V0, float C0, float* flow_in, float* conc_in, int tank_id){
    float total_flow = 0.0f;
    for (int i = 0; i < config->actuator_count; i++){
        total_flow += flow_in[i] * conc_in[i];
    }

    Tank* tank = find_tank_by_id(config, tank_id);

    if(config->actuators[0].state == false && config->actuators[1].state == false && config->actuators[2].state && tank_id == 1){
        return tank->conc; // No flow in but only flow out, concentration remains the same
    }
    
    if (tank->volume == 0.0f){
        return 0.0f; // Avoid division by zero
    }
    
    float numerator = (C0 * V0) + (total_flow * config->delta_t);
    float new_concentration = ( numerator / (tank->volume));
    return new_concentration;
}

float update_temp (ConfigData* config, float V0, float T0, float* flow_in, float* temp_in, int tank_id){
    float total_temp = 0.0f;
    for (int i = 0; i < config->actuator_count; i++){
        total_temp += flow_in[i] * temp_in[i];
    }
    
    // Add heat input from heaters
    float Q_heat = 0.0f;
    for (int j = 0; j < config->heater_count; j++) {
        Heater* heater = &config->heaters[j];
        if (heater->tank_id == tank_id && heater->state) {
            Q_heat = heater->power / heater->watt_per_degree;
        }
    }
    Tank* tank = find_tank_by_id(config, tank_id);

    if(tank->volume == 0.0f){
        return 0.0f; // Avoid division by zero
    }

    if(config->actuators[2].state && tank_id == 1){
        return tank->temp; // No flow in, temperature remains the same
    }

    float new_temp = (T0 * V0 + total_temp * config->delta_t + Q_heat * config->delta_t) / tank->volume;
    return new_temp;
}

int apply_physics(ConfigData* config) {
    for (int i = 0; i < config->tank_count; i++) {
        if(config->tanks[i].id > 0){
            Tank* tank = &config->tanks[i];
            float C0 = tank->conc;
            float V0 = tank->volume;
            float T0 = tank->temp;
            float flow_in[MAX_TANKS_IN] = {0.0f};
            float temp_in[MAX_TANKS_IN] = {0.0f};
            float conc_in[MAX_TANKS_IN] = {0.0f};
            
            for(int j = 0; j < config->actuator_count; j++){
                get_input_data (config, j, tank->id, &flow_in[j], &temp_in[j], &conc_in[j]);
            }

            float flow_out = get_flow_out(config, tank->id);
            
            config->tanks[i].volume = update_volume (config, V0, &flow_in[0], flow_out);
            
            config->tanks[i].conc = update_conc (config, V0, C0, &flow_in[0], &conc_in[0], tank->id);

            config->tanks[i].temp = update_temp (config, V0, T0, &flow_in[0], &temp_in[0], tank->id);

            // Control if the tank 3 has reached 500L
            if (tank->id == 3 && config->tanks[i].volume >= 500.0f) {
                printf("Tank 3 has reached %.1f L - Simulation terminated\n", config->tanks[i].volume);
                return 1;  // Signal termination
            }
        }
    }
    return 0;  // Simulation completed without termination
}

