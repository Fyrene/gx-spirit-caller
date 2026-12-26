#include "../../../src/overlay002/Ov002_CanActivateRopeOfSpirit.c"

#include "checks.h"

int check_Ov002_CanActivateRopeOfSpirit(void *card, void *context)
{
    return Ov002_CanActivateRopeOfSpirit(card, context != 0);
}
