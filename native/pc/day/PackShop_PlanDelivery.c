#include "day.h"

void PackShop_PlanDelivery(void) {
    int i;
    int threshold;

    func_020a9950(gSharedState.frame);
    for (i = 0; i < 26; i++) {
        int kind = gSave.packs[i].state;
        if (kind == 0) {
            continue;
        }
        switch (kind) {
        default:
            threshold = 15;
            break;
        case 2:
            threshold = 20;
            break;
        case 3:
        case 4:
            threshold = 25;
            break;
        }
        if (gSave.packs[i].stock < threshold) {
            gSave.packs[i].delivery = func_020a991c() % 21 + 20;
        }
    }
}
