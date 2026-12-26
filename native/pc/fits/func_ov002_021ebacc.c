typedef struct {
    char _pad[0x30];
    unsigned int id : 13;
} Row021ebacc;

extern char data_ov002_022cf16c[];
extern char data_ov002_022cf1a4[];

int func_ov002_021ebacc(void *self, int player, int idx) {
    (void)self;
    if (idx >= 5)
        return 0;
    int off = idx * 0x14;
    int poff = (player & 1) * 0x868;
    char *row = data_ov002_022cf16c + poff;
    Row021ebacc *slot = (Row021ebacc *)(row + off);
    if (slot->id == 0)
        return 0;
    char *row2 = data_ov002_022cf1a4 + poff;
    return *(unsigned short *)(off + row2) == 0;
}

#include "fits.h"

int fit_func_ov002_021ebacc(void *card, int side, int slot)
{
    return func_ov002_021ebacc(card, side, slot);
}
