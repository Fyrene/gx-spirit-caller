#include "../../../src/overlay002/Ov002_CanActivateAgainstLowLevelDefender.c"

#include "checks.h"

int check_Ov002_CanActivateAgainstLowLevelDefender(void *card, void *context)
{
    (void)card;
    (void)context;
    return Ov002_CanActivateAgainstLowLevelDefender();
}
