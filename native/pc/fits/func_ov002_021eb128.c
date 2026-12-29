#include "../../../src/overlay002/Ov002_FitsSlotTargetableOpposingFaceUp.c"

#include "fits.h"

int fit_func_ov002_021eb128(void *card, int side, int slot)
{
    return Ov002_FitsSlotTargetableOpposingFaceUp(card, side, slot);
}
