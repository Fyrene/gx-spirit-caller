#include "game/ov002_duel.h"

typedef struct {
    unsigned short f0;
    struct {
        unsigned short side : 1;
        unsigned short idx : 5;
        unsigned short rest : 10;
    } f2;
    struct {
        unsigned short pad : 6;
        unsigned short val : 9;
        unsigned short rest : 1;
    } f4;
} Self;

extern int Ov002_CanActivateSummonTrapMonster(Self *s, int x);
extern void Ov002_StartSpecialSummon(int a, void *b, int c, int d, int e);

int Ov002_ResolvePlaceTrapAsMonster(Self *self, int x) {
    int mode = 1;
    int val = self->f4.val;
    Ov002Slot *p = &gOv002_Duel.players[self->f2.side & 1].slots[self->f2.idx];
    if (val != p->card.index * 2 + p->card.player) {
        return 0;
    }
    if (Ov002_CanActivateSummonTrapMonster(self, x) == 0) {
        return 0;
    }
    if (self->f0 != 0x1472) {
        if (self->f0 == 0x1aca) {
            mode = 2;
        }
    } else {
        mode = 2;
    }
    Ov002_StartSpecialSummon(self->f2.side, &gOv002_Duel.players[self->f2.side & 1].slots[self->f2.idx], 1, mode, 1);
    return 0;
}

#include "adapter.h"

GX_CONTEXT_FLAG(Ov002_ResolvePlaceTrapAsMonster)
