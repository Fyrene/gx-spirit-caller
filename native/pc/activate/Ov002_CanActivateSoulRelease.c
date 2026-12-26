#include "../../../src/overlay002/Ov002_CanActivateSoulRelease.c"

#include "checks.h"

int check_Ov002_CanActivateSoulRelease(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateSoulRelease(card);
}
