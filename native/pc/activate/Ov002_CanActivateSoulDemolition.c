#include "../../../src/overlay002/Ov002_CanActivateSoulDemolition.c"

#include "checks.h"

int check_Ov002_CanActivateSoulDemolition(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateSoulDemolition(card);
}
