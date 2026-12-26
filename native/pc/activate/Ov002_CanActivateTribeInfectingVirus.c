#include "../../../src/overlay002/Ov002_CanActivateTribeInfectingVirus.c"

#include "checks.h"

int check_Ov002_CanActivateTribeInfectingVirus(void *card, void *context)
{
    return Ov002_CanActivateTribeInfectingVirus(card, context != 0);
}
