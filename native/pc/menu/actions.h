#pragma once
#include <stdint.h>
typedef struct {
    uint16_t active, flags;
    int keys[3];
    unsigned age[3];
    int entries[3], shrink, selected, delay, width, preference, count, pressed, blink;
} PcActions;
int Ov002_AcquireActionButtonTiles(PcActions *, int);
void Ov002_DrawActionLabel(PcActions *);
void Ov002_DrawActionMenu(void *);
