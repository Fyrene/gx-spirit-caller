#include "../../../src/overlay002/Ov002_FitsSlotOpposingAffectedCard.c"

#include "fits.h"

int fit_func_ov002_021f192c(void *card, int side, int slot)
{
    return Ov002_FitsSlotOpposingAffectedCard(card, side, slot);
}
