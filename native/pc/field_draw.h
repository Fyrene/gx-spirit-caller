#pragma once
#include "board_message.h"

typedef struct {
    int state, index, step, timer;
} PcFieldSequence;

void Ov002_LoadFieldSpellBackground(char *, int);
void pc_draw_field(PcFieldSequence *sequence);
extern PcFieldSequence gOv002_DuelBanner;
unsigned pc_field_layout(void);
void Ov002_StartDuelBannerMode(PcFieldSequence *, unsigned, int);
void Ov002_UpdatePhaseBanner(PcFieldSequence *);
void Ov002_UpdateNextTurnBanner(PcFieldSequence *);
void pc_open_round(PcFieldSequence *,int,int,CloseBoardEffect);
void Ov002_AnimateRoundBanner(PcFieldSequence *,BoardSound,CloseBoardEffect);
void pc_animate_start(PcFieldSequence *, BoardSound);
void pc_animate_result(PcFieldSequence *, BoardSound);
void pc_update_field(PcFieldSequence *, BoardSound);
