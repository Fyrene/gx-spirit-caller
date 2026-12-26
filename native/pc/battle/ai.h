#pragma once
#include <stddef.h>
#include "game/ov002_duel.h"

typedef struct PcAiCard {
    u16 id;
    u16 side:1, zone:5, tag:6, mode:2, flip:1, rest:1;
    u16 pad4:6, code:9, pad5:1;
    char pad[14];
    unsigned int value;
} PcAiCard;

typedef struct {
    unsigned card;
    int (*function)(PcAiCard *card, PcAiCard *other);
} PcAiEntry;

int Ov002_EffectFitsSlot(void *card, int player, int slot);

/* These arrays are compiled for the host, never overlaid on EUR bytes. */
_Static_assert(sizeof(PcAiEntry) == 16 &&
               offsetof(PcAiEntry, function) == 8, "x64 card table");
int func_ov002_02297158(int player, const PcAiEntry *record);
int func_ov002_02285dd0(int player, int flag);
int func_ov002_02297c80(int player, int flag);
