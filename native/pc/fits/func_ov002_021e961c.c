#include "../../../src/overlay002/Ov002_FitsSlotDestroyAllMonsters.c"

#include "fits.h"

int fit_func_ov002_021e961c(void *card, int side, int slot)
{
    return Ov002_FitsSlotDestroyAllMonsters(card, side, slot);
}
