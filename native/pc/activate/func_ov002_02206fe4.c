#include "../../../src/overlay002/Ov002_CanActivateWithTwoOrMoreListableCards.c"

#include "checks.h"

int check_Ov002_CanActivateWithTwoOrMoreListableCards(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateWithTwoOrMoreListableCards(card);
}
