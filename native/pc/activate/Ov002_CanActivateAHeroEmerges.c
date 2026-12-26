#include "../../../src/overlay002/Ov002_CanActivateAHeroEmerges.c"

#include "checks.h"

int check_Ov002_CanActivateAHeroEmerges(void *card, void *context)
{
    return Ov002_CanActivateAHeroEmerges(card, context != 0);
}
