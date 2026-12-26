#include "game/scene2d.h"
extern int Store_GetClerk(void);

int Store_GetPresentCount(void) {
    GetSystemWork();
    switch (Store_GetClerk()) {
    case 1:
        return gSave.spentAtTome / 5000U;
    case 2:
    case 3:
        return gSave.spentElsewhere / 5000U;
    default:
        return 0;
    }
}
