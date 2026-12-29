#include "../../../src/overlay002/Ov002_FitsSlotDestroyAllOtherSpellTraps.c"

#include "fits.h"

int fit_func_ov002_021eb704(void *card, int side, int slot)
{
    return Ov002_FitsSlotDestroyAllOtherSpellTraps(card, side, slot);
}
