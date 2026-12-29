#include "game/scene2d.h"

int Puzzle_TakeCompleted(int bit)
{
    int ret = 0;

    if (gSave.puzzles.complete & (1 << bit)) {
        if (!(gSave.puzzles.said & (1 << bit)))
            ret = 1;
    }
    if (ret) {
        gSave.puzzles.said |= 1 << bit;
    }
    return ret;
}
