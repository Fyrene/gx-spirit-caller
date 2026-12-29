#include "game/system_work.h"
extern int Duelist_GetDuelCount(int);
extern int Duelist_GetPlaceRevealChance(int);

int Duelist_CanRollPlaceReveal(int arg0) {
    GetSystemWork();
    if (Duelist_GetDuelCount(arg0) < 5) {
        goto ret0;
    }
    if (Duelist_GetPlaceRevealChance(arg0) > 0) {
        return 1;
    }
ret0:
    return 0;
}
