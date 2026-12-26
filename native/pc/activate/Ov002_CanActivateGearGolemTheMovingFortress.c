#include "../../../src/overlay002/Ov002_CanActivateGearGolemTheMovingFortress.c"

#include "checks.h"

int check_Ov002_CanActivateGearGolemTheMovingFortress(void *card, void *context)
{
    return Ov002_CanActivateGearGolemTheMovingFortress(card, context != 0);
}
