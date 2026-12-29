#include "game/scene2d.h"

int Tutorial_TakeCompleted(int bit)
{
    int ret = 0;

    if (gSave.tutorial.complete & (1 << bit)) {
        if (!(gSave.tutorial.said & (1 << bit)))
            ret = 1;
    }
    if (ret) {
        gSave.tutorial.said |= 1 << bit;
    }
    return ret;
}
