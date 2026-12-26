#include "../../../src/overlay002/Ov002_CanActivateDestinyHeroFearMonger.c"

#include "checks.h"

int check_Ov002_CanActivateDestinyHeroFearMonger(void *card, void *context)
{
    return Ov002_CanActivateDestinyHeroFearMonger(card, context != 0);
}
