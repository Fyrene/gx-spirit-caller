#include "../../../src/overlay002/Ov002_FitsSlotDestroyFaceUpTargetByRule.c"

#include "fits.h"

int fit_func_ov002_021e8dd4(void *card, int side, int slot)
{
    return Ov002_FitsSlotDestroyFaceUpTargetByRule(card, side, slot);
}
