#include "../../../src/overlay002/Ov002_CanActivateSuperConductorTyranno.c"

#include "checks.h"

int check_Ov002_CanActivateSuperConductorTyranno(void *card, void *context)
{
    return Ov002_CanActivateSuperConductorTyranno(card, context != 0);
}
