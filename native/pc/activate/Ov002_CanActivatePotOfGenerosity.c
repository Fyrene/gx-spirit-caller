#include "../../../src/overlay002/Ov002_CanActivatePotOfGenerosity.c"

#include "checks.h"

int check_Ov002_CanActivatePotOfGenerosity(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivatePotOfGenerosity(card);
}
