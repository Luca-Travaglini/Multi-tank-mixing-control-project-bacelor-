#ifndef parser_file_h
#define parser_file_h

#define MAX_TANKS 10
#define MAX_ACTUATORS 20
#define MAX_HEATERS 10
#define MAX_ID_LENGTH 10

#include <stdbool.h>

typedef struct {
    int id;
    float volume, capacity, conc, temp;
} Tank;

//pump and valve:
typedef struct{
    char id[MAX_ID_LENGTH];  // Handle IDs like "V12", "P21"
    int from, to, max_flow;
    bool state;  // true for open, false for closed
} Attuator;     

typedef struct {
    char id[MAX_ID_LENGTH];  //  Handle IDs like "H2"
    int tank_id, power, watt_per_degree;
    bool state;  // true if on, false if off
} Heater;

// Structure to hold all parsed configuration data
typedef struct {
    Tank tanks[MAX_TANKS];
    Attuator actuators[MAX_ACTUATORS];
    Heater heaters[MAX_HEATERS];
    int tank_count;
    int actuator_count;
    int heater_count;
    float evap_coeff;
    float delta_t;
    
    // Boolean states for rules 3 processing
    bool volume_state;
    bool temp_state;
    bool conc_state1;
    bool conc_state2;
} ConfigData;

// Function declarations
void list_available_config_files(const char* directory);
int read_csv_file_config(ConfigData* config, const char* filename);
void print_config_data(ConfigData* config);
void chose_configuration(char* config_file_chosed, char* rules_file_chosed);

#endif