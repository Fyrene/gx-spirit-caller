#include "../../../src/overlay002/Ov002_FitsSlotOwnTargetExceptStoredSlot.c"

#include "fits.h"

int fit_func_ov002_021edce8(void *card, int side, int slot)
{
    return Ov002_FitsSlotOwnTargetExceptStoredSlot(card, side, slot);
}
