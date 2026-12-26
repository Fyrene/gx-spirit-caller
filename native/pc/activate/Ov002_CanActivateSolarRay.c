#include "../../../src/overlay002/Ov002_CanActivateSolarRay.c"

#include "checks.h"

int check_Ov002_CanActivateSolarRay(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateSolarRay(card);
}
