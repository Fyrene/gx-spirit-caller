#include "../../../src/overlay002/Ov002_CanActivateChaosEnd.c"

#include "checks.h"

int check_Ov002_CanActivateChaosEnd(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateChaosEnd(card);
}
