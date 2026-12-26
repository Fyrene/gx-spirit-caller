#pragma once
#include <stddef.h>
#include "game/ov002_duel.h"

#include "../duel_trigger.h"
typedef PcTrigger PcAiCard;
_Static_assert(sizeof(PcAiCard)==24 && offsetof(PcAiCard,value)==20,"EUR trigger card");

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
