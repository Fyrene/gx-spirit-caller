#pragma once
#include "game/ov002_duel.h"

typedef struct {
    u16 f0;
    u16 flag0:1;
    u16 field:5;
    u16 rest:8;
    u16 flag14:1;
    u16 unused:1;
    u16 pad:4;
    u16 flag4:1;
    u16 rest4:11;
} Card021c1e44;
_Static_assert(sizeof(Card021c1e44)==6, "effect descriptor prefix");
int Ov002_CanMoveSlotByEffect(Card021c1e44 *a, int player, int slot, int mode, int check);
unsigned int Ov002_FilterMovableSlots(Card021c1e44 *a, unsigned int mask, int b, int c);
