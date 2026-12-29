#include "../../../src/overlay002/Ov002_FitsSlotOwnMonsterByOwnerOrLink.c"

#include "fits.h"

int fit_func_ov002_021ecbd0(void *card, int side, int slot)
{
    return Ov002_FitsSlotOwnMonsterByOwnerOrLink(card, side, slot);
}
