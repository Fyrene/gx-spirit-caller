#include "../../../src/overlay002/Ov002_CanActivateOnceWithDeck.c"

#include "checks.h"

int check_Ov002_CanActivateOnceWithDeck(void *card, void *context)
{
    return Ov002_CanActivateOnceWithDeck(card, context);
}
