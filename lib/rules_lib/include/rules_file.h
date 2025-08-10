#ifndef rules_file_h
#define rules_file_h
#define MAX_RULES_LENGTH 20
#define MAX_OPERATOR_LENGTH 5
#include "parser_file.h"

typedef struct {
    int tank_id;
    const char operator[MAX_OPERATOR_LENGTH];  // "<" or ">"
    float threshold;
    const char action[MAX_RULES_LENGTH];    // "OPEN", "CLOSE", "START", "STOP", "TURN_ON", "TURN_OFF"
    const char device_id[MAX_RULES_LENGTH]; // ID of the actuator or heater
    const char condition_type[MAX_RULES_LENGTH]; // "LEVEL", "CONC", "TEMP"
} DataRules;

// Function to read rules file and apply conditions
int apply_rules(ConfigData* config, const char* rules_file);
void update_bool_states_and_pump(ConfigData* config);
Attuator* find_actuator_by_id(ConfigData* config, const char* actuator_id);
Heater* find_heater_by_id(ConfigData* config, const char* heater_id);
Tank* find_tank_by_id(ConfigData* config, int tank_id);
int process_bool_state_action(ConfigData* config, DataRules* rules);
bool check_condition(float tank_value, const char* operator, float threshold);

#endif