#include "day.h"

void PackShop_SellSome(void) {
    int i;
    int dec;
    SavedPack *p;

    func_020a9950(gSharedState.frame);
    p = gSave.packs;
    for (i = 0; i < 26; i++, p++) {
        switch (p->state) {
        case 0:
            continue;
        case 1:
            dec = func_020a991c() % 4;
            break;
        case 2:
            dec = func_020a991c() % 4 + 1;
            break;
        case 3:
        case 4:
            dec = func_020a991c() % 4 + 2;
            break;
        default:
            dec = 0;
            break;
        }
        if (p->stock < dec) {
            p->stock = 0;
        } else {
            p->stock = p->stock - dec;
        }
    }
}
