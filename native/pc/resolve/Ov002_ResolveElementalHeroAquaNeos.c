struct S { unsigned short f0; unsigned short b : 1; };
extern int gOv002_Chain[];
#include "game/ov002_duel.h"
extern unsigned short gOv002_DuelRequestAndReply[];
extern void Ov002_RequestRandomHandChoice(int a, int b);

int Ov002_ResolveElementalHeroAquaNeos(struct S *p) {
    int idx;
    switch (gOv002_Chain[0x5a8 / 4]) {
    case 0x80:
        idx = 1 - p->b;
        if (gOv002_Duel.players[idx & 1].handCount == 0) return 0;
        Ov002_RequestRandomHandChoice(idx, 0);
        return 0x7f;
    case 0x7f:
        idx = 1 - p->b;
        Ov002_DestroyHandCard(idx, gOv002_DuelRequestAndReply[0xb0 / 2],
                            &gOv002_Duel.players[idx & 1].hand[gOv002_DuelRequestAndReply[0xb0 / 2]], 1);
        return 0;
    }
    return 0;
}

#include "adapter.h"

GX_TRIGGER(Ov002_ResolveElementalHeroAquaNeos)
