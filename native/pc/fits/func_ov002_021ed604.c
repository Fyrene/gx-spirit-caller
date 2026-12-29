#include "../../../src/overlay002/Ov002_FitsSlotOwnFaceUpTargetByCardRule.c"

#include "fits.h"

int fit_func_ov002_021ed604(void *card, int side, int slot)
{
    return Ov002_FitsSlotOwnFaceUpTargetByCardRule(card, side, slot);
}
