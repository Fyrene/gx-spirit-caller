#include "../../../src/overlay002/Ov002_CanActivateMacroCosmos.c"

#include "checks.h"

int check_Ov002_CanActivateMacroCosmos(void *card, void *context)
{
    return Ov002_CanActivateMacroCosmos(card, context != 0);
}
