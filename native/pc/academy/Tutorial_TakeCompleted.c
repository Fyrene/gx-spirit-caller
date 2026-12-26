#include "game/scene2d.h"

int Tutorial_TakeCompleted(int bit)
{
    int ret = 0;

    if (gSave.tutorialComplete & (1 << bit)) {
        if (!(gSave.tutorialCompleteSaid & (1 << bit)))
            ret = 1;
    }
    if (ret) {
        gSave.tutorialCompleteSaid |= 1 << bit;
    }
    return ret;
}
