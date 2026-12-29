#include "../../../src/overlay002/Ov002_FitsSlotOwnTargetBesideFreeZone.c"

#include "fits.h"

int fit_func_ov002_021f3000(void *card, int side, int slot)
{
    return Ov002_FitsSlotOwnTargetBesideFreeZone(card, side, slot);
}
