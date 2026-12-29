#include "game/ov002_duel.h"

struct arg { unsigned short a; unsigned short b0 : 1; unsigned short b1 : 15; };

extern int Card_IsMonster(int a);
extern int Ov002_GoesToGrave(int a);
extern int Ov002_DealEffectDamage(struct arg *p, int b, int c);
extern void Ov002_SendDeckTopToGrave(int a, int b, int c);
extern void Ov002_BeginEventGroup(void);
extern void Ov002_EndEventGroup(void);

int Ov002_ResolveDestructionOfDestiny(struct arg *p) {
    unsigned i;
    int n;
    Ov002_BeginEventGroup();
    Ov002_SendDeckTopToGrave(p->b0, 3, 0);
    n = 0;
    for (i = 0; i < (gOv002_Duel.players[p->b0 & 1].deckCount >= 3 ? 3 : gOv002_Duel.players[p->b0 & 1].deckCount); i++) {
        if (Card_IsMonster(gOv002_Duel.players[p->b0 & 1].deck[i].id) == 0) {
            Ov002CardWord *e = &gOv002_Duel.players[p->b0 & 1].deck[i];
            if (Ov002_GoesToGrave(e->index * 2 + e->player) != 0) n++;
        }
    }
    Ov002_DealEffectDamage(p, p->b0, n * 1000);
    Ov002_EndEventGroup();
    return 0;
}

#include "adapter.h"

GX_TRIGGER(Ov002_ResolveDestructionOfDestiny)
