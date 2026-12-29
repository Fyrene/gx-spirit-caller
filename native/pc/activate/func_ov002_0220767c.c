#include "../../../src/overlay002/Ov002_CanActivateWithOtherHandCard.c"

#include "checks.h"

int check_Ov002_CanActivateWithOtherHandCard(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateWithOtherHandCard(card);
}
