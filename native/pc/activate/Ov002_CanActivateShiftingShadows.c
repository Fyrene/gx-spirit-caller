#include "../../../src/overlay002/Ov002_CanActivateShiftingShadows.c"

#include "checks.h"

int check_Ov002_CanActivateShiftingShadows(void *card, void *context)
{
    return Ov002_CanActivateShiftingShadows(card, context != 0);
}
