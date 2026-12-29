#include "../../../src/overlay002/Ov002_FitsSlotOpposingAttackPosition.c"

#include "fits.h"

int fit_func_ov002_021ebd5c(void *card, int side, int slot)
{
    return Ov002_FitsSlotOpposingAttackPosition(card, side, slot);
}
