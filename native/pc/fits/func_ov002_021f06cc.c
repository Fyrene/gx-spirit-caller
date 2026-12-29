#include "../../../src/overlay002/Ov002_FitsSlotDestroyOpposingUpToAttack.c"

#include "fits.h"

int fit_func_ov002_021f06cc(void *card, int side, int slot)
{
    return Ov002_FitsSlotDestroyOpposingUpToAttack(card, side, slot);
}
