#include <nitro/mi.h>

#include "game/scene2d.h"
extern void Puzzle_ListShown(int *buf);

int Puzzle_UpdateShown(void) {
    int buf[2];
    int changed = 0;
    int i;

    Puzzle_ListShown(buf);
    for (i = 0; i < 2; i++) {
        if ((buf[i] ^ (int)gSave.puzzlesShown[i]) != 0) {
            changed = 1;
            break;
        }
    }
    Copy32(buf, gSave.puzzlesShown, sizeof buf);
    return changed;
}
