#include "../../../src/overlay002/Ov002_FitsSlotDestroySetSpellTrap.c"

#include "fits.h"

int fit_func_ov002_021ea044(void *card, int side, int slot)
{
    return Ov002_FitsSlotDestroySetSpellTrap(card, side, slot);
}
