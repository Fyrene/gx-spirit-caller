#include "../../../src/overlay002/Ov002_CanActivateMiracleRestoring.c"

#include "checks.h"

int check_Ov002_CanActivateMiracleRestoring(void *card, void *context)
{
    return Ov002_CanActivateMiracleRestoring(card, context != 0);
}
