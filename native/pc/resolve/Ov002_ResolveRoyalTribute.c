#include "game/ov002_duel.h"

struct Self { unsigned short f0; unsigned short bit:1; unsigned short rest:15; };
struct State { char pad[0x5a8]; int state; int step; };
extern struct State gOv002_Chain;

extern int Card_IsMonster(int x);
extern void Ov002_DiscardHandCard(int arg0, int arg1, int arg2);
extern void Ov002_QueueSetHandOpen(int self_thing, int arg1);
int Ov002_ResolveRoyalTribute(struct Self *self) {
    switch (gOv002_Chain.state) {
    case 0x80:
        Ov002_QueueSetHandOpen(self->bit, 1);
        Ov002_QueueSetHandOpen(1-self->bit, 1);
        gOv002_Chain.step=0;
        return 0x7f;
    case 0x7f: {
        unsigned int i;
        unsigned int side = gOv002_Duel.turnPlayer ^ gOv002_Chain.step;
        i=0; if (i < gOv002_Duel.players[side&1].handCount) { do {
            if(Card_IsMonster(gOv002_Duel.players[side&1].hand[i].id))
                Ov002_DiscardHandCard(side, i, side != self->bit ? 1 : 0);
            ++i;
        } while (i < gOv002_Duel.players[side&1].handCount); }
        ++gOv002_Chain.step;
        return gOv002_Chain.step < 2 ? 0x7f : 0x7e;
    }
    case 0x7e:
        Ov002_QueueSetHandOpen(self->bit, 0);
        Ov002_QueueSetHandOpen(1-self->bit, 0);
        return 0;
    }
    return 0;
}

#include "adapter.h"

GX_TRIGGER(Ov002_ResolveRoyalTribute)
