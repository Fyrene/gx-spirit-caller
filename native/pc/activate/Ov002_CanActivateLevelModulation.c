#include "../../../src/overlay002/Ov002_CanActivateLevelModulation.c"

#include "checks.h"

int check_Ov002_CanActivateLevelModulation(void *card, void *context)
{
    return Ov002_CanActivateLevelModulation(card, context != 0);
}
