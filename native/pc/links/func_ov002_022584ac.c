/* Ov002_ChangeSelectedBattlePosition: if cmd is 8 or 9, fire a 6-arg event built from the
 * shared duel block; always clear the +0xD50 status word on the way out. */

#include "game/ov002_duel.h"
extern int Ov002_QueueChangePosition(int a, int b, int c, int d, int e, int f);

void Ov002_ChangeSelectedBattlePosition(int a) {
    if (a != 8 && a != 9)
        goto skip;
    Ov002_QueueChangePosition(gOv002_Duel.selectedPlayer,
                              gOv002_Duel.selectedArea + gOv002_Duel.selectedIndex, 0,
                              0, 0, 0);
skip:
    gOv002_Duel.selectionDone = 0;
}
