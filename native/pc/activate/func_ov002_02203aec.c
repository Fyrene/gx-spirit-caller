#include "../../../src/overlay002/Ov002_CanActivateWithTwoListableCards.c"

#include "checks.h"

int check_Ov002_CanActivateWithTwoListableCards(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateWithTwoListableCards(card);
}
