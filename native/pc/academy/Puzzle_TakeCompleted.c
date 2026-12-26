#include "game/scene2d.h"

int Puzzle_TakeCompleted(int bit)
{
    int ret = 0;

    if (gSave.puzzlesComplete & (1 << bit)) {
        if (!(gSave.puzzlesCompleteSaid & (1 << bit)))
            ret = 1;
    }
    if (ret) {
        gSave.puzzlesCompleteSaid |= 1 << bit;
    }
    return ret;
}
