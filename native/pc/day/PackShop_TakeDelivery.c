#include "day.h"

void PackShop_TakeDelivery(void) {
    int i;
    int x = 0;
    SavedPack *p;

    if (((gSave.looks & LOOKS_SPIRIT) >> LOOKS_SPIRIT_SHIFT) - 1 == 2) {
        switch (gSave.spiritStates[2].level) {
        case 0:
            x = 5;
            break;
        case 1:
            x = 10;
            break;
        case 2:
            x = 20;
            break;
        }
    }
    p = gSave.packs;
    for (i = 0; i < 26; i++, p++) {
        p->stock = p->stock + (x + p->delivery);
        p->delivery = 0;
        if (p->stock > 0x32) {
            p->stock = 0x32;
        }
        Pack_DrawRarities(i + 1);
    }
}
