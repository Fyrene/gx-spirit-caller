#pragma once

typedef struct {
    int state, index, step, timer;
} PcFieldSequence;

void pc_draw_field(PcFieldSequence *sequence);
