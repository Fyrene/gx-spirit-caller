#include "../../../src/overlay002/Ov002_FitsSlotTakeControlByAttribute.c"

#include "fits.h"

int fit_func_ov002_021f11f4(void *card, int side, int slot)
{
    return Ov002_FitsSlotTakeControlByAttribute(card, side, slot);
}
