#include "../../../src/overlay002/Ov002_CanActivateHuntingInstinct.c"

#include "checks.h"

int check_Ov002_CanActivateHuntingInstinct(void *card, void *context)
{
    return Ov002_CanActivateHuntingInstinct(card, context != 0);
}
