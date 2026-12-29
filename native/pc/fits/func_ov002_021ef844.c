#include "../../../src/overlay002/Ov002_FitsSlotSendEquipOrDestroyEnemyMonster.c"

#include "fits.h"

int fit_func_ov002_021ef844(void *card, int side, int slot)
{
    return Ov002_FitsSlotSendEquipOrDestroyEnemyMonster(card, side, slot);
}
