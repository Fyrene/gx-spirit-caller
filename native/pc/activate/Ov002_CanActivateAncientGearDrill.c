#include "../../../src/overlay002/Ov002_CanActivateAncientGearDrill.c"

#include "checks.h"

int check_Ov002_CanActivateAncientGearDrill(void *card, void *context)
{
    return Ov002_CanActivateAncientGearDrill(card, context != 0);
}
