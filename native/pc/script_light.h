#pragma once
#include "script_lifecycle.h"
typedef struct {
    short direction[3];
    unsigned short color;
} PcLight;
typedef struct {
    PcScriptState state;
    PcLight slots[4];
} PcLightScript;
typedef struct {
    unsigned direction, color;
} PcLightWords;
extern PcLightWords pc_lights[4];
int pc_update_light(PcLightScript *, const PcScriptPools *);
