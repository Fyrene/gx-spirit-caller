#pragma once
#include "../duel_trigger.h"
int Ov002_AiShouldFlipBeforeTribute(int player, int index);
int Ov002_CountFittingSlotsOf(void *card, int side);
static inline int CountTargets(int player, int slot, int id, const Ov002CardWord *entry, int opponent) {
    PcTrigger card = {
        .id = id, .side = player, .slot = slot, .mode = 1, .copy = entry->index * 2 + entry->player};
    return Ov002_CountFittingSlotsOf(&card, opponent);
}
