#include "game/ov002_duel.h"

struct Arg {
    u16 f0;
    u16 side : 1;
    u16 slot : 5;
    u16 rest : 10;
    u16 low : 6;
    u16 value : 9;
    u16 high : 1;
};

extern int Ov002_ReturnSlotToDeck(void *a, int b, int c);
int Ov002_ResolveReturnActiveSelfToDeck(struct Arg *p) {
    int side = p->side;
    int slot = p->slot;
    Ov002CardWord *entry = &gOv002_Duel.players[side & 1].slots[slot].card;
    if (p->value != (entry->index * 2 + entry->player)) return 0;
    if (gOv002_Duel.players[side & 1].slots[slot].active == 0) return 0;
    Ov002_ReturnSlotToDeck(p, side, slot);
    return 0;
}

#include "adapter.h"

GX_TRIGGER(Ov002_ResolveReturnActiveSelfToDeck)
