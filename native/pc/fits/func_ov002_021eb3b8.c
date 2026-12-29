#include "../../../src/overlay002/Ov002_FitsSlotSummonTrapStatThreshold.c"

#include "fits.h"

int fit_func_ov002_021eb3b8(void *card, int side, int slot)
{
    return Ov002_FitsSlotSummonTrapStatThreshold(card, side, slot);
}
