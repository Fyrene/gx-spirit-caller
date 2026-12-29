#include "../../../src/overlay002/Ov002_FitsSlotDestroyExceptOwnFieldAndSource.c"

#include "fits.h"

int fit_func_ov002_021efcf4(void *card, int side, int slot)
{
    return Ov002_FitsSlotDestroyExceptOwnFieldAndSource(card, side, slot);
}
