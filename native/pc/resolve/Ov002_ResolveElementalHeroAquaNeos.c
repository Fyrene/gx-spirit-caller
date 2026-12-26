struct S { unsigned short f0; unsigned short b : 1; };
extern int data_ov002_022ce288[];
#include "game/ov002_duel.h"
extern unsigned short data_ov002_022d0e6c[];
extern void Ov002_DestroyHandCard(int self, int a, Ov002CardWord *card, int c);
extern void func_ov002_0226af78(int a, int b);

int Ov002_ResolveElementalHeroAquaNeos(struct S *p) {
    int idx;
    switch (data_ov002_022ce288[0x5a8 / 4]) {
    case 0x80:
        idx = 1 - p->b;
        if (data_ov002_022cf16c.players[idx & 1].handCount == 0) return 0;
        func_ov002_0226af78(idx, 0);
        return 0x7f;
    case 0x7f:
        idx = 1 - p->b;
        Ov002_DestroyHandCard(idx, data_ov002_022d0e6c[0xb0 / 2],
                            &data_ov002_022cf16c.players[idx & 1].hand[data_ov002_022d0e6c[0xb0 / 2]], 1);
        return 0;
    }
    return 0;
}

#include "adapter.h"

GX_TRIGGER(Ov002_ResolveElementalHeroAquaNeos)
