#include "../../../src/overlay002/Ov002_CanActivateDSpirit.c"

#include "checks.h"

int check_Ov002_CanActivateDSpirit(void *card, void *context)
{
    return Ov002_CanActivateDSpirit(card, context != 0);
}
