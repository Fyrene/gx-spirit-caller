#include "../../../src/overlay002/Ov002_CanActivateBeckoningLight.c"

#include "checks.h"

int check_Ov002_CanActivateBeckoningLight(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateBeckoningLight(card);
}
