#include "game/ov002_duel_bytes.h"
#include "../../../src/overlay002/ov002_core.h"

extern int Ov002_IsNormalMonsterInSlot(int player, int idx);
extern int Ov002_GetSlotLevel(int player, int slot);

int Ov002_FitsSlotTheLawOfTheNormal(void *card, int player, int idx) {
    (void)card;
    Ov002CardWord *slot;
    int row;

    if (idx >= 5) {
        return 0;
    }

    row = (player & 1) * 0x868;
    slot = (Ov002CardWord *)(gOv002_Duel + row + 0x30 + idx * 20);
    if (slot->id == 0) {
        return 0;
    }
    if (*(u16 *)(gOv002_Duel_SlotActive + row + idx * 20) == 0) {
        return 0;
    }
    if (Ov002_IsNormalMonsterInSlot(player, idx) == 0) {
        return 0;
    }
    if (Ov002_GetSlotLevel(player, idx) <= 2) {
        return 1;
    }
    return 0;
}

#include "fits.h"

int fit_Ov002_FitsSlotTheLawOfTheNormal(void *card, int side, int slot)
{
    return Ov002_FitsSlotTheLawOfTheNormal(card, side, slot);
}
