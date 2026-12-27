#pragma once
#ifdef GX_DIRECT
enum {
    PC_FOCUS_SCRIPT=80, PC_SUPPORT_SCRIPT, PC_CUTIN_SCRIPT,
    PC_SHOP_CARD, PC_SHOP_BACKGROUND, PC_SHOP_PACK, PC_SHOP_OPENING,
    PC_CARD_LIST, PC_RECIPE_FRAME, PC_CARD_INFO, PC_RECIPE_LIST, PC_CARD_DIALOG,
    PC_RECIPE_MENU, PC_RECIPE_CARDS, PC_CARD_MODEL, PC_PACK_INFO, PC_PACK_FRAME,
    PC_PACK_LIST, PC_CARD_POPUP, PC_PASSWORD_CARD, PC_PASSWORD_KEYPAD,
    PC_CREDIT_PAIRS, PC_CREDIT_ROLL, PC_SCRIPT_COUNT
};
#else
enum { PC_SCRIPT_COUNT=80 };
#endif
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
