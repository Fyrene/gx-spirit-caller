#include "../../../src/overlay002/Ov002_FitsSlotTakeControlTarget.c"

#include "fits.h"

int fit_func_ov002_021e7868(void *card, int side, int slot)
{
    return Ov002_FitsSlotTakeControlTarget(card, side, slot);
}
