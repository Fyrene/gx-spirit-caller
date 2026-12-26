#include "../../../src/overlay002/Ov002_CanActivatePrimalSeed.c"

#include "checks.h"

int check_Ov002_CanActivatePrimalSeed(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivatePrimalSeed(card);
}
