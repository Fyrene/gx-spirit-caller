#include "../../../src/overlay002/Ov002_CanActivateChaosGreed.c"

#include "checks.h"

int check_Ov002_CanActivateChaosGreed(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateChaosGreed(card);
}
