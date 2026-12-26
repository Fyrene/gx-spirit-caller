#pragma once
#include "script_player.h"
typedef struct { PcScriptSlot *script; int texture, palette; } PcCardFocus;
extern PcCardFocus data_ov002_022d1b64;
void func_ov002_022b52c4(PcCardFocus *);
void func_ov002_022b52e4(PcCardFocus *,int);
void func_ov002_022b53c4(PcCardFocus *);
void pc_prepare_focus_layers(void);
void func_ov002_022b5180(PcCardFocus *, int);
void func_ov002_0229a414(int);
int pc_focus_kind(void);
void func_ov002_022b540c(void *focus);
