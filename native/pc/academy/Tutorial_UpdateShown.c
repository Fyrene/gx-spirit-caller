/* Tutorial_UpdateShown: refresh two 8-word bitfield snapshots from
 * gSave (+0x1868 / +0x1888) via Tutorial_ListShown, report whether the
 * first snapshot differs from what was previously stored, then commit the
 * fresh snapshots back and run the deferred-task drain CardData_Free. */

#include <nitro/mi.h>

#include "game/scene2d.h"
extern void Tutorial_ListShown(int *out1, int *out2);

int Tutorial_UpdateShown(void) {
    int buf20[8];
    int buf0[8];
    int result = 0;
    int i;

    CardData_Load(gSave.language);
    Tutorial_ListShown(buf20, buf0);

    for (i = 0; i < 8; i++) {
        if ((buf20[i] ^ (int)gSave.tutorialShown[i]) != 0) {
            result = 1;
            break;
        }
    }

    Copy32(buf20, gSave.tutorialShown, sizeof buf20);
    Copy32(buf0, gSave.tutorialRead, sizeof buf0);
    CardData_Free();

    return result;
}
