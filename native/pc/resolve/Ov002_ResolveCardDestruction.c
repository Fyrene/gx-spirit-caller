#include "game/ov002_duel.h"

struct Obj {
    unsigned short f0;
    unsigned short side : 1;
    unsigned short rest : 15;
    unsigned short a : 2;
    unsigned short skip : 1;
    unsigned short b : 13;
    unsigned short f6;
    unsigned short counts[2];
};
struct State { char pad[0x5a8]; int state; };
extern struct State gOv002_Chain;

extern void Ov002_DiscardHandCard(int arg0, int arg1, int arg2);
extern int Ov002_DrawCards(int a, int b);
extern void Ov002_BeginEventGroup(void);
extern void Ov002_EndEventGroup(void);
int Ov002_ResolveCardDestruction(struct Obj *p) {
    int i, j, side;
    int state;
    if (p->skip) return 0;
    switch (state = gOv002_Chain.state) {
    case 0x80:
        for (i = 0; i < 2; i++) {
            side = gOv002_Duel.turnPlayer ^ i;
            p->counts[side] = gOv002_Duel.players[side & 1].handCount;
            for (j = gOv002_Duel.players[side & 1].handCount - 1; j >= 0; j--) {
                Ov002_DiscardHandCard(side, j, p->side != side ? 1 : 0);
            }
        }
        return 0x7f;
    case 0x7f:
        Ov002_BeginEventGroup();
        Ov002_DrawCards(gOv002_Duel.turnPlayer, p->counts[gOv002_Duel.turnPlayer]);
        return 0x7e;
    case 0x7e:
        side = 1 - gOv002_Duel.turnPlayer;
        Ov002_DrawCards(side, p->counts[side]);
        Ov002_EndEventGroup();
        return 0x7d;
    }
    return 0;
}

#include "adapter.h"

GX_TRIGGER(Ov002_ResolveCardDestruction)
