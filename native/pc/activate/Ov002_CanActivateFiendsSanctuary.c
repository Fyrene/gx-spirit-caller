#include "../../../src/overlay002/Ov002_CanActivateFiendsSanctuary.c"

#include "checks.h"

int check_Ov002_CanActivateFiendsSanctuary(void *card, void *context)
{
    return Ov002_CanActivateFiendsSanctuary(card, context != 0);
}
