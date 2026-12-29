#include "../../../src/overlay002/Ov002_FitsSlotTakeOpposingLevelThreeOrLess.c"

#include "fits.h"

int fit_func_ov002_021ee23c(void *card, int side, int slot)
{
    return Ov002_FitsSlotTakeOpposingLevelThreeOrLess(card, side, slot);
}
