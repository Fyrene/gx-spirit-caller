#include "../../../src/overlay002/Ov002_CanActivateFrontlineBase.c"

#include "checks.h"

int check_Ov002_CanActivateFrontlineBase(void *card, void *context)
{
    return Ov002_CanActivateFrontlineBase(card, context != 0);
}
