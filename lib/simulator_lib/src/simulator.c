#include <stdio.h>
#include "parser_file.h"
#include "simulator.h"

// Calcola il flusso totale verso un serbatoio
static float get_flow_to_tank(ConfigData* config, int tank_id) {
    float flow = 0.0f;
    for (int i = 0; i < config->actuator_count; i++) {
        if (config->actuators[i].to == tank_id && config->actuators[i].state) {
            flow += config->actuators[i].max_flow;
        }
    }
    return flow;
}

// Calcola il flusso totale in uscita da un serbatoio
static float get_flow_from_tank(ConfigData* config, int tank_id) {
    float flow = 0.0f;
    for (int i = 0; i < config->actuator_count; i++) {
        if (config->actuators[i].from == tank_id && config->actuators[i].state) {
            flow += config->actuators[i].max_flow;
        }
    }
    return flow;
}

void apply_physics(ConfigData* config) {
    for (int i = 0; i < config->tank_count; i++) {
        Tank* tank = &config->tanks[i];
        float V0 = tank->volume;

        // Flussi
        float flow_in = get_flow_to_tank(config, tank->id);
        float flow_out = get_flow_from_tank(config, tank->id);

        // Aggiorna volume (considerando evaporazione)
        tank->volume += (flow_in - flow_out) * config->delta_t - (config->evap_coeff * V0);
        if (tank->volume > tank->capacity) tank->volume = tank->capacity;
        if (tank->volume < 0) tank->volume = 0;

        // Calcola concentrazione in ingresso (media pesata)
        float total_conc = 0.0f;
        float total_flow = 0.0f;
        for (int j = 0; j < config->actuator_count; j++) {
            Attuator* a = &config->actuators[j];
            if (a->to == tank->id && a->state) {
                Tank* source_tank = &config->tanks[a->from];
                total_conc += source_tank->conc * a->max_flow;
                total_flow += a->max_flow;
            }
        }
        float C_in = 0.0f;
        if (total_flow > 0) {
            C_in = total_conc / total_flow;
        }
        // Aggiorna concentrazione
        if (tank->volume > 0) {
            tank->conc = ((tank->conc * V0) + (C_in * flow_in * config->delta_t)) / tank->volume;
        } else {
            tank->conc = 0;
        }

        // Calcola temperatura in ingresso (media pesata)
        float total_temp = 0.0f;
        total_flow = 0.0f;
        for (int j = 0; j < config->actuator_count; j++) {
            Attuator* a = &config->actuators[j];
            if (a->to == tank->id && a->state) {
                Tank* source_tank = &config->tanks[a->from];
                total_temp += source_tank->temp * a->max_flow;
                total_flow += a->max_flow;
            }
        }
        float T_in = tank->temp; // Default to current temp if no flow
        if (total_flow > 0) {
            T_in = total_temp / total_flow;

        // Somma l'apporto dei riscaldatori
        float heat_input = 0.0f;
        for (int j = 0; j < config->heater_count; j++) {
            Heather* heater = &config->heaters[j];
            if (heater->tank_id == tank->id && heater->state) {
                heat_input += heater->power / heater->watt_per_degree;
            }
        }

        // Aggiorna temperatura
                if (tank->volume > 0) {
                    tank->temp = ((tank->temp * V0) + (T_in * flow_in * config->delta_t) + (heat_input * config->delta_t)) / tank->volume;
                } else {
                    tank->temp = 0;
                }
            }
        }
    }

