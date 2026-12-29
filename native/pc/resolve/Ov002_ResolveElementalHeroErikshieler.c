#include "game/ov002_duel.h"

struct Global { char pad[0x5a8]; int state; int count; };
extern struct Global gOv002_Chain;

extern int Ov002_QueueMoveCopyRemovedToDeck(unsigned int arg0, unsigned int arg1);
extern void Ov002_QueueDeckShuffle(int arg0);
extern void Ov002_BeginEventGroup(void);
extern void Ov002_EndEventGroup(void);
int Ov002_ResolveElementalHeroErikshieler(void) {
    int side = gOv002_Duel.turnPlayer ^ gOv002_Chain.count;
    Ov002CardWord *r;
    switch (gOv002_Chain.state) {
    case 0x80:
        gOv002_Chain.count = 0;
        Ov002_BeginEventGroup();
        return 0x7f;
    case 0x7f:
        if (gOv002_Duel.players[side & 1].removedCount == 0) return 0x7d;
        /* fall through */
    case 0x7e:
        if (gOv002_Duel.players[side & 1].removedCount != 0) {
            r = &gOv002_Duel.players[side & 1].removed[gOv002_Duel.players[side & 1].removedCount - 1];
            Ov002_QueueMoveCopyRemovedToDeck(side, r->index * 2 + r->player);
            return 0x7e;
        }
        Ov002_QueueDeckShuffle(side);
        return 0x7d;
    case 0x7d:
        if (++gOv002_Chain.count < 2) return 0x7f;
        Ov002_EndEventGroup();
        return 0;
    }
    return 0;
}

#include "adapter.h"

GX_NO_ARGUMENT(Ov002_ResolveElementalHeroErikshieler)
