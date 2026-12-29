/* Ov002_CanActivateSummonFromListWithDiscard: family 3 sibling. */
extern int Ov002_CanActivateSpecialSummonFromList(void *self, int arg);
extern int Ov002_CanActivateWithDiscardCost(void *self, int arg);

int Ov002_CanActivateSummonFromListWithDiscard(void *self, int arg) {
    if (Ov002_CanActivateSpecialSummonFromList(self, arg) == 0) return 0;
    return Ov002_CanActivateWithDiscardCost(self, arg) != 0;
}

#include "checks.h"

int check_Ov002_CanActivateSummonFromListWithDiscard(void *card, void *context)
{
    return Ov002_CanActivateSummonFromListWithDiscard(card, context != 0);
}
