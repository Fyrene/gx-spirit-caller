#include "../../../src/overlay002/Ov002_FitsSlotAffectedToken.c"

#include "fits.h"

int fit_func_ov002_021efefc(void *card, int side, int slot)
{
    return Ov002_FitsSlotAffectedToken(card, side, slot);
}
