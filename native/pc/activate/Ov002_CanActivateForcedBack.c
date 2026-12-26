#include "../../../src/overlay002/Ov002_CanActivateForcedBack.c"

#include "checks.h"

int check_Ov002_CanActivateForcedBack(void *card, void *context)
{
    return Ov002_CanActivateForcedBack(card, context != 0);
}
