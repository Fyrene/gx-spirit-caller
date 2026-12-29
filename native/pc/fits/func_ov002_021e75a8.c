#include "../../../src/overlay002/Ov002_FitsSlotTrapOrSetDestruction.c"

#include "fits.h"

int fit_func_ov002_021e75a8(void *card, int side, int slot)
{
    return Ov002_FitsSlotTrapOrSetDestruction(card, side, slot);
}
