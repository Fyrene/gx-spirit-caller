#include "day/day.h"

int Pack_TakeNewMark(int n) {
    SavedPack *e;

    if (n > 0) {
        e = &gSave.packs[n - 1];
        Pack_UpdateState(n);
        if (e->newMark == 1) {
            e->newMark = 0;
            return 1;
        }
    }
    return 0;
}
