#ifndef rules_file_h
#define rules_file_h

#include "parser_file.h"

// Function to read rules file and apply conditions
int apply_rules(ConfigData* config, const char* rules_file);
void update_bool_states_and_pump(ConfigData* config);
Attuator* find_actuator_by_id(ConfigData* config, const char* actuator_id);
Heater* find_heater_by_id(ConfigData* config, const char* heater_id);
Tank* find_tank_by_id(ConfigData* config, int tank_id);
int process_bool_state_action(ConfigData* config, int tank_id, const char* operator, float threshold, const char* device_id, const char* condition_type);
bool check_condition(float tank_value, const char* operator, float threshold);
#endif