#include "../../../src/overlay002/Ov002_CanActivateMagicalExplosion.c"

#include "checks.h"

int check_Ov002_CanActivateMagicalExplosion(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateMagicalExplosion(card);
}
