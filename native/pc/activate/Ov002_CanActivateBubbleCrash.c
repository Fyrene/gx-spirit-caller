#include "../../../src/overlay002/Ov002_CanActivateBubbleCrash.c"

#include "checks.h"

int check_Ov002_CanActivateBubbleCrash(void *card, void *context)
{
    (void)card;
    (void)context;
    return Ov002_CanActivateBubbleCrash();
}
