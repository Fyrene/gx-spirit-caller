#include "../../../src/overlay002/Ov002_FitsSlotFaceUpTargetWithDifferentId.c"

#include "fits.h"

int fit_func_ov002_021f020c(void *card, int side, int slot)
{
    return Ov002_FitsSlotFaceUpTargetWithDifferentId(card, side, slot);
}
