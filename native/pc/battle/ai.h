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
int Ov002_AiTryActivateCard(int player, const PcAiEntry *record);
int Ov002_AiChooseAttacker(int player, int flag);
int Ov002_AiTryBattleCards(int player, int flag);
