#include "../../../src/overlay002/Ov002_FitsSlotSendWithinLevelTwelve.c"

#include "fits.h"

int fit_func_ov002_021f2d38(void *card, int side, int slot)
{
    return Ov002_FitsSlotSendWithinLevelTwelve(card, side, slot);
}
