#pragma once
#include "board_message.h"

typedef struct {
    int state, index, step, timer;
} PcFieldSequence;

void func_ov002_022aab4c(char *, int);
void pc_draw_field(PcFieldSequence *sequence);
extern PcFieldSequence data_ov002_022d1400;
unsigned pc_field_layout(void);
void func_ov002_022a57b8(PcFieldSequence *, unsigned, int);
void func_ov002_022a4a30(PcFieldSequence *);
void func_ov002_022a4ed8(PcFieldSequence *);
void pc_open_round(PcFieldSequence *,int,int,CloseBoardEffect);
void func_ov002_022a3b84(PcFieldSequence *,BoardSound,CloseBoardEffect);
void pc_animate_start(PcFieldSequence *, BoardSound);
void pc_animate_result(PcFieldSequence *, BoardSound);
void pc_update_field(PcFieldSequence *, BoardSound);
