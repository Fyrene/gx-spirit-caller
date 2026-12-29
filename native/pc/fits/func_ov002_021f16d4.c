#include "../../../src/overlay002/Ov002_FitsSlotOpposingCardTarget.c"

#include "fits.h"

int fit_func_ov002_021f16d4(void *card, int side, int slot)
{
    return Ov002_FitsSlotOpposingCardTarget(card, side, slot);
}
