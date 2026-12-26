#include "../../../src/overlay002/Ov002_CanActivateHornOfHeaven.c"

#include "checks.h"

int check_Ov002_CanActivateHornOfHeaven(void *card, void *context)
{
    return Ov002_CanActivateHornOfHeaven(card, context != 0);
}
