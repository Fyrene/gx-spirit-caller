#pragma once
#include "script_player.h"

typedef struct { const void *commands; unsigned kind; } PcScriptPart;
typedef struct {
    int (*init[7])(int);
    void *(*create[7])(const void *);
    PcScriptOperation release[7];
    int (*finish[7])(void);
    int (*shutdown)(void);
} PcScriptPools;
extern const PcScriptPools pc_script_pools;
extern const PcScriptOps pc_script_ops;
const PcScriptPart *duel_script_parts(unsigned index,unsigned *count);
unsigned *duel_script_header(unsigned index);
void *Script_Open(unsigned *script);
int Script_Close(PcScriptSlot *);
int ScriptPlayer_Finish(void);
