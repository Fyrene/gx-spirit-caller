/* Ov002_CanActivateSummonWithDeckOrList: guard Ov002_CanSpecialSummon(bit0)==0 -> 0. If cf17c
 * per-player int is 0, resolve val=Ov002_GetCardListArgument(self) and guard
 * Ov002_CountListableCards(bit0,f0,val)==0 -> 0. Else return 1. */
typedef unsigned short u16;
struct S0220d4d0F2 { u16 bit0 : 1; u16 pad : 15; };
struct S0220d4d0 { u16 f0; struct S0220d4d0F2 f2; };

extern char gOv002_Duel_DeckCount[];
extern int Ov002_CanSpecialSummon(int a);
extern int Ov002_GetCardListArgument(struct S0220d4d0 *self);
extern int Ov002_CountListableCards(int bit0, unsigned short f0, int val);

int Ov002_CanActivateSummonWithDeckOrList(struct S0220d4d0 *self, int unused1) {
    (void)unused1;
    if (Ov002_CanSpecialSummon(self->f2.bit0) == 0)
        return 0;
    if (*(int *)(gOv002_Duel_DeckCount + (self->f2.bit0 & 1) * 0x868) == 0) {
        int val = Ov002_GetCardListArgument(self);
        if (Ov002_CountListableCards(self->f2.bit0, self->f0, val) == 0)
            return 0;
    }
    return 1;
}

#include "checks.h"

int check_Ov002_CanActivateSummonWithDeckOrList(void *card, void *context)
{
    return Ov002_CanActivateSummonWithDeckOrList(card, context != 0);
}
