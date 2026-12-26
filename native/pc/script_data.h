#pragma once
#include "script_lifecycle.h"
typedef struct {
    unsigned *resource;
    int count;
} PcEffectDefinition;
extern PcEffectDefinition data_ov002_022cd090[78];
int duel_script_data_load(const char *path);
const void *duel_command_ref(const void *operand);
const void *duel_config_at(const unsigned *operand, int n);
const unsigned *duel_input_at(const unsigned *operand, int n);
int duel_check_input_contracts(void);
typedef struct {
    unsigned short colors[4];
    unsigned indices[4];
    short direction[4][3];
} PcLightDefaults;
const PcLightDefaults *pc_light_defaults(void);
const unsigned *duel_track_at(const unsigned *operand,int n);
const char *duel_path_ref(const unsigned *operand,int n);
