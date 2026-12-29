#include "../../../src/overlay002/Ov002_FitsSlotDestroyOtherCardTarget.c"

#include "fits.h"

int fit_func_ov002_021f17d4(void *card, int side, int slot)
{
    return Ov002_FitsSlotDestroyOtherCardTarget(card, side, slot);
}
