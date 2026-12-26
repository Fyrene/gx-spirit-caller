#include "../../../src/overlay002/Ov002_CanActivateCollectedPower.c"

#include "checks.h"

int check_Ov002_CanActivateCollectedPower(void *card, void *context)
{
    (void)card;
    (void)context;
    return Ov002_CanActivateCollectedPower();
}
