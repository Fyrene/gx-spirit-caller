#include "../../../src/overlay002/Ov002_CanActivateWithCardsInOpposingDeck.c"

#include "checks.h"

int check_Ov002_CanActivateWithCardsInOpposingDeck(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateWithCardsInOpposingDeck(card);
}
