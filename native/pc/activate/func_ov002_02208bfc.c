/* Ov002_CanActivateSendSelfToLevelUp: gate on Ov002_CanSlotGoToGrave(bit0,field1_5) then
 * Ov002_CanSpecialSummon(bit0). If gOv002_Duel_DeckCount[bit0*0x868] (byte
 * offset) is already nonzero, return 1. Otherwise call
 * Ov002_GetCardListArgument(self), post via Ov002_CountListableCards(bit0, val0,
 * that result), returning its truth value.
 */
typedef unsigned short u16;

struct SA0 {
    u16 val0;
    u16 bit0 : 1;
    u16 field1_5 : 5;
};

extern char gOv002_Duel_DeckCount[];
extern int Ov002_CanSlotGoToGrave(int bit0, int field1_5);
extern int Ov002_CanSpecialSummon(int a);
extern int Ov002_GetCardListArgument(struct SA0 *self);
extern int Ov002_CountListableCards(int bit0, u16 val0, int c);

int Ov002_CanActivateSendSelfToLevelUp(struct SA0 *a0, int unused1) {
    (void)unused1;
    int r;

    if (Ov002_CanSlotGoToGrave(a0->bit0, a0->field1_5) == 0) {
        return 0;
    }
    if (Ov002_CanSpecialSummon(a0->bit0) == 0) {
        return 0;
    }

    if (*(int *)(gOv002_Duel_DeckCount + (a0->bit0 & 1) * 0x868) != 0) {
        goto return_one;
    }

    r = Ov002_GetCardListArgument(a0);
    if (Ov002_CountListableCards(a0->bit0, a0->val0, r) == 0) {
        return 0;
    }

return_one:
    return 1;
}

#include "checks.h"

int check_Ov002_CanActivateSendSelfToLevelUp(void *card, void *context)
{
    return Ov002_CanActivateSendSelfToLevelUp(card, context != 0);
}
