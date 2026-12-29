#include "../../../src/overlay002/Ov002_FitsSlotAddClockCounters.c"

#include "fits.h"

int fit_func_ov002_021f33c8(void *card, int side, int slot)
{
    return Ov002_FitsSlotAddClockCounters(card, side, slot);
}
