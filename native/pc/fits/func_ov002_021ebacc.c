typedef struct {
    char _pad[0x30];
    unsigned int id : 13;
} Row021ebacc;

extern char gOv002_Duel[];
extern char gOv002_Duel_SlotActive[];

int Ov002_FitsSlotFaceDownMonster(void *self, int player, int idx) {
    (void)self;
    if (idx >= 5)
        return 0;
    int off = idx * 0x14;
    int poff = (player & 1) * 0x868;
    char *row = gOv002_Duel + poff;
    Row021ebacc *slot = (Row021ebacc *)(row + off);
    if (slot->id == 0)
        return 0;
    char *row2 = gOv002_Duel_SlotActive + poff;
    return *(unsigned short *)(off + row2) == 0;
}

#include "fits.h"

int fit_func_ov002_021ebacc(void *card, int side, int slot)
{
    return Ov002_FitsSlotFaceDownMonster(card, side, slot);
}
