#include "../../../src/overlay002/Ov002_CanActivateWithEmptyHand.c"

#include "checks.h"

int check_Ov002_CanActivateWithEmptyHand(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateWithEmptyHand(card);
}
