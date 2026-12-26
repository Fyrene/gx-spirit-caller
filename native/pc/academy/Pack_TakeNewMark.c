#include "day/day.h"

int Pack_TakeNewMark(int n) {
    SavedPack *e;

    if (n > 0) {
        e = &gSave.packs[n - 1];
        Pack_UpdateState(n);
        if (e->unk19 == 1) {
            e->unk19 = 0;
            return 1;
        }
    }
    return 0;
}
