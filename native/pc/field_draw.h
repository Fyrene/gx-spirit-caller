#pragma once

typedef struct {
    int state, index, step, timer;
} PcFieldSequence;

void pc_draw_field(PcFieldSequence *sequence);
extern PcFieldSequence data_ov002_022d1400;
unsigned pc_banner_mode(void);
void func_ov002_022a57b8(PcFieldSequence *, unsigned, int);
void func_ov002_022a4a30(PcFieldSequence *);
void func_ov002_022a4ed8(PcFieldSequence *);
