#include "../../../src/overlay002/Ov002_CanActivateWithCardsInOwnDeck.c"

#include "checks.h"

int check_Ov002_CanActivateWithCardsInOwnDeck(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateWithCardsInOwnDeck(card);
}
