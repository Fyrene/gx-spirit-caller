#include "../../../src/overlay002/Ov002_CanActivateAbyssSoldier.c"

#include "checks.h"

int check_Ov002_CanActivateAbyssSoldier(void *card, void *context)
{
    return Ov002_CanActivateAbyssSoldier(card, context != 0);
}
