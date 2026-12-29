#include "../../../src/overlay002/Ov002_FitsSlotExchangeControl.c"

#include "fits.h"

int fit_func_ov002_021e9860(void *card, int side, int slot)
{
    return Ov002_FitsSlotExchangeControl(card, side, slot);
}
