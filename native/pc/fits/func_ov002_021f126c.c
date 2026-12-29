#include "../../../src/overlay002/Ov002_FitsSlotTributeForFusion.c"

#include "fits.h"

int fit_func_ov002_021f126c(void *card, int side, int slot)
{
    return Ov002_FitsSlotTributeForFusion(card, side, slot);
}
