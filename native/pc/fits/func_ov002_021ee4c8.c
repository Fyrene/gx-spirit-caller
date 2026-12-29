#include "../../../src/overlay002/Ov002_FitsSlotOwnLevelSumOrGroupExclusion.c"

#include "fits.h"

int fit_func_ov002_021ee4c8(void *card, int side, int slot)
{
    return Ov002_FitsSlotOwnLevelSumOrGroupExclusion(card, side, slot);
}
