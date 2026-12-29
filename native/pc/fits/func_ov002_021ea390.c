#include "../../../src/overlay002/Ov002_FitsSlotTributeByStats.c"

#include "fits.h"

int fit_func_ov002_021ea390(void *card, int side, int slot)
{
    return Ov002_FitsSlotTributeByStats(card, side, slot);
}
