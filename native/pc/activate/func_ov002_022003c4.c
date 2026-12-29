#include "../../../src/overlay002/Ov002_CanActivateWithCardsInOpposingHand.c"

#include "checks.h"

int check_Ov002_CanActivateWithCardsInOpposingHand(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateWithCardsInOpposingHand(card);
}
