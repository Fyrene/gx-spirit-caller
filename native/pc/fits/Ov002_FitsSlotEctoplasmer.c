#include "../../../src/overlay002/ov002_core.h"
extern char data_ov002_022cf1a4[];
extern int Ov002_CanTribute(int a, int, int);

int Ov002_FitsSlotEctoplasmer(void *card, int side, int idx) {
    (void)card;
    if (Ov002_CanTribute(D016C->f_cec, side, idx) == 0) return 0;
    char *row = data_ov002_022cf1a4 + (side & 1) * 0x868;
    return *(unsigned short *)(row + idx * 0x14) != 0;
}

#include "fits.h"

int fit_Ov002_FitsSlotEctoplasmer(void *card, int side, int slot)
{
    return Ov002_FitsSlotEctoplasmer(card, side, slot);
}
