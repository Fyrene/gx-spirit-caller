#include "../../../src/overlay002/Ov002_CanActivateHeroSpirit.c"

#include "checks.h"

int check_Ov002_CanActivateHeroSpirit(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateHeroSpirit(card);
}
