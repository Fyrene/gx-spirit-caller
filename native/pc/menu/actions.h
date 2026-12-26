#pragma once
#include <stdint.h>
typedef struct {
    uint16_t active, flags;
    int keys[3];
    unsigned age[3];
    int entries[3], shrink, selected, delay, width, preference, count, pressed, blink;
} PcActions;
int func_ov002_022ae374(PcActions *, int);
void func_ov002_022af1f0(PcActions *);
void func_ov002_022af304(void *);
