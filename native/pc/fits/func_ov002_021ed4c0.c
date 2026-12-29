#include "../../../src/overlay002/Ov002_FitsSlotSendSpecifiedOwnMonster.c"

#include "fits.h"

int fit_func_ov002_021ed4c0(void *card, int side, int slot)
{
    return Ov002_FitsSlotSendSpecifiedOwnMonster(card, side, slot);
}
