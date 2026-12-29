#include "game/ov002_duel.h"

struct Self { unsigned short id; unsigned short side:1; unsigned short rest:15; };
extern char gOv002_Chain[];

extern int Card_IsMonster(int x);
extern int Ov002_CountFreeMonsterZones(int arg0);
extern int Ov002_CanSpecialSummon(int a);
extern int Ov002_CanSpecialSummonCard(int arg0, int arg1);
extern void Ov002_DiscardHandCard(int arg0, int arg1, int arg2);
extern void Ov002_RequestChooseOtherHandCard(int arg0, int arg1, int arg2);
extern void Ov002_StartSpecialSummonAskPosition(int side, void *p, int c, int d);
int Ov002_ResolveAHeroEmerges(struct Self *self) {
    int slot;
    int card;
    switch (*(int *)(gOv002_Chain + 0x5a8)) {
    case 0x80:
        if (!Ov002_CountFreeMonsterZones(self->side)) return 0;
        if (!Ov002_CanSpecialSummon(self->side)) return 0;
        if (!gOv002_Duel.players[self->side & 1].handCount) return 0;
        Ov002_RequestChooseOtherHandCard(1 - self->side, self->id, 0);
        return 0x7f;
    case 0x7f:
        slot = gOv002_Duel.replyValues[0];
        card = gOv002_Duel.players[self->side & 1].hand[slot].id;
        if (Card_IsMonster(card) && Ov002_CanSpecialSummonCard(self->side, card)) {
            Ov002_StartSpecialSummonAskPosition(self->side, &gOv002_Duel.players[self->side & 1].hand[slot], 1, 0);
        } else {
            Ov002_DiscardHandCard(self->side, slot, 0);
        }
        return 0;
    }
    return 0;
}

#include "adapter.h"

GX_TRIGGER(Ov002_ResolveAHeroEmerges)
