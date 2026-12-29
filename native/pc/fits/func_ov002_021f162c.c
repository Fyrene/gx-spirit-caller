#include "../../../src/overlay002/Ov002_FitsSlotDestroyOpposingCardTarget.c"

#include "fits.h"

int fit_func_ov002_021f162c(void *card, int side, int slot)
{
    return Ov002_FitsSlotDestroyOpposingCardTarget(card, side, slot);
}
