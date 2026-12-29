#pragma once
#include "script_player.h"
typedef struct { PcScriptSlot *script; int texture, palette; } PcCardFocus;
extern PcCardFocus gOv002_CardTextView;
void Ov002_InitCardTextView(PcCardFocus *);
void Ov002_ShowCardTextForId(PcCardFocus *,int);
void Ov002_UpdateCardText(PcCardFocus *);
void pc_prepare_focus_layers(void);
void Ov002_SetCardTextVisible(PcCardFocus *, int);
void Ov002_SetCardTextView(int);
int pc_focus_kind(void);
void Ov002_DrawCardText(void *focus);
