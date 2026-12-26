#include "../../../src/overlay002/Ov002_CanActivateLightenTheLoad.c"

#include "checks.h"

int check_Ov002_CanActivateLightenTheLoad(void *card, void *context)
{
    return Ov002_CanActivateLightenTheLoad(card, context != 0);
}
