#include "../../../src/overlay002/Ov002_CanActivateWithCardsInBothHands.c"

#include "checks.h"

int check_Ov002_CanActivateWithCardsInBothHands(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateWithCardsInBothHands(card);
}
