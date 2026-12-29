#include "../../../src/overlay002/Ov002_FitsSlotDestroyOtherSetCard.c"

#include "fits.h"

int fit_func_ov002_021f1dc8(void *card, int side, int slot)
{
    return Ov002_FitsSlotDestroyOtherSetCard(card, side, slot);
}
