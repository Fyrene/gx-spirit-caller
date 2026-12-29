#pragma once
#include "script_lifecycle.h"
typedef struct {
    unsigned *resource;
    int count;
} PcEffectDefinition;
extern PcEffectDefinition gOv002_SpriteEffectDefinitions[78];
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
const unsigned *duel_track_at(const unsigned *operand, int n);
const char *duel_path_ref(const unsigned *operand, int n);
/* Packed record families. Return an actual relocation site for validation. */
enum PcCardTable {
    PC_MAGIC,
    PC_RESULTS,
    PC_MONSTERS,
    PC_PLANES,
    PC_GUARD,
    PC_FLOAT,
    PC_EXTRA_SHAPES,
    PC_PLANE_SHAPES,
    PC_SHOP_BASE_MODELS,
    PC_SHOP_PACK_MODELS,
    PC_SHOP_SHAPES,
    PC_DECK_MODELS,
    PC_PACK_SHAPE,
    PC_CREDIT_SHAPES,
    PC_CREDIT_MODEL,
    PC_TABLE_COUNT
};
const unsigned *pc_table_operand(enum PcCardTable);
const unsigned *duel_bg_at(const unsigned *site,int index);
const unsigned *duel_sprite_at(const unsigned *site,int index,int animated);
const char *duel_sprite_path(const unsigned *site);
