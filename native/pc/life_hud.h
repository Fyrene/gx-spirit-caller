#pragma once
#include <stddef.h>

typedef struct {
    int enabled, visible, progress, first, second, unused, frames;
    int slide[2], life[2], unknown[2], portrait[2], timer[2];
    int delta[2], change[2], scale, mode, delay, reserved, held, countdown;
} PcLifeHud;

_Static_assert(offsetof(PcLifeHud,life) == 0x24 && offsetof(PcLifeHud,scale) == 0x54 &&
               offsetof(PcLifeHud,countdown) == 0x68, "shared duel HUD");
