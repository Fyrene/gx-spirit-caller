#include "../../../src/overlay002/Ov002_CanActivateTheFluteOfSummoningDragon.c"

#include "checks.h"

int check_Ov002_CanActivateTheFluteOfSummoningDragon(void *card, void *context)
{
    return Ov002_CanActivateTheFluteOfSummoningDragon(card, context != 0);
}
