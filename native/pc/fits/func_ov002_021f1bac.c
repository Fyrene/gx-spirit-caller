#include "../../../src/overlay002/Ov002_FitsSlotSpellCounterTarget.c"

#include "fits.h"

int fit_func_ov002_021f1bac(void *card, int side, int slot)
{
    return Ov002_FitsSlotSpellCounterTarget(card, side, slot);
}
