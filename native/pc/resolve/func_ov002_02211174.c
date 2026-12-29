#include "game/ov002_duel.h"

struct Ov002Self { unsigned short f0; unsigned short f2; unsigned short pad:2, blocked:1, rest:13; };
extern char gOv002_Chain[];

extern int Ov002_GetSlotType(int player, int slot);
extern int Ov002_TryChangePosition(struct Ov002Self *self, int player, int idx, int arg3, int arg4);
extern unsigned int Ov002_DestroySlots(void *a, unsigned int b);
int Ov002_ResolveDestroyJarAndTurnDragons(struct Ov002Self *self) {
    int mask, side, idx, shift;
    if (self->blocked) return 0;
    switch (*(int *)(gOv002_Chain + 0x5a8)) {
    case 0x80:
        mask = 0;
        for (side = 0, shift = 0; side < 2; side++, shift += 16) {
            idx = 5;
            for (; idx < 10; idx++) {
                if (gOv002_Duel.players[side & 1].slots[idx].card.id == 0x10ef && gOv002_Duel.players[side & 1].slots[idx].active)
                    mask |= 1 << (idx + shift);
            }
        }
        Ov002_DestroySlots(self, mask);
        return mask ? 0x7f : 1;
    case 0x7f: {
        int side;
        Ov002Slot *card;
        char *base;
        int player, idx;
        for (side = 0; side < 2; side++) {
            player = gOv002_Duel.turnPlayer ^ side;
            card = gOv002_Duel.players[player & 1].slots;
            base = (char *)&gOv002_Duel.players[player & 1];
            for (idx = 0; idx < 5; idx++) {
                if (card->card.id && *(unsigned short *)(base + 0x38) && *(unsigned short *)(base + 0x36) && Ov002_GetSlotType(player, idx) == 1)
                    Ov002_TryChangePosition(self, player, idx, 0, 0);
                card++;
                base += 20;
            }
        }
        return 1;
    }
    }
    return 0;
}

#include "adapter.h"

GX_TRIGGER(Ov002_ResolveDestroyJarAndTurnDragons)
