#include "../../../src/overlay002/Ov002_FitsSlotTakeControlFaceUpByRule.c"

#include "fits.h"

int fit_func_ov002_021ec1a4(void *card, int side, int slot)
{
    return Ov002_FitsSlotTakeControlFaceUpByRule(card, side, slot);
}
