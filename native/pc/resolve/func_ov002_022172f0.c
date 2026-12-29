#include "game/ov002_duel.h"

struct Entry {
    int side, slot, unused, value;
    char pad[0x1c];
    int busy;
    char tail[8];
};

extern struct Entry gOv002_BattleSides[];

extern int Ov002_ReturnSlotToHand(void *a, int b, int c);
int Ov002_ResolveReturnAttackerToHand(void *a) {
    struct Entry *entry = &gOv002_BattleSides[gOv002_Duel.turnPlayer];
    if (entry->busy == 0) {
        Ov002CardWord *word = &gOv002_Duel.players[entry->side & 1].slots[entry->slot].card;
        if (entry->value == (word->index * 2 + word->player))
            Ov002_ReturnSlotToHand(a, entry->side, entry->slot);
    }
    return 0;
}

#include "adapter.h"

GX_TRIGGER(Ov002_ResolveReturnAttackerToHand)
