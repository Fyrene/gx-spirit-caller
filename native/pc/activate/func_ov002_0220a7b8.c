/* Ov002_CanActivateDiscardOncePerTurn: family 3 sibling. */
extern int Ov002_CanActivateOncePerTurn(void *self, int arg);
extern int Ov002_CanActivateWithDiscardCost(void *self, int arg);

int Ov002_CanActivateDiscardOncePerTurn(void *self, int arg) {
    if (Ov002_CanActivateOncePerTurn(self, arg) == 0) return 0;
    return Ov002_CanActivateWithDiscardCost(self, arg) != 0;
}

#include "checks.h"

int check_Ov002_CanActivateDiscardOncePerTurn(void *card, void *context)
{
    return Ov002_CanActivateDiscardOncePerTurn(card, context != 0);
}
