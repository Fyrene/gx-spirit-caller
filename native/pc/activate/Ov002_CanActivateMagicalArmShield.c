#include "../../../src/overlay002/Ov002_CanActivateMagicalArmShield.c"

#include "checks.h"

int check_Ov002_CanActivateMagicalArmShield(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateMagicalArmShield(card);
}
