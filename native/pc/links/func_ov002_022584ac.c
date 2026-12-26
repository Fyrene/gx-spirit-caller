/* func_ov002_022584ac: if cmd is 8 or 9, fire a 6-arg event built from the
 * shared duel block; always clear the +0xD50 status word on the way out. */

#include "game/ov002_duel.h"
extern int Ov002_QueueChangePosition(int a, int b, int c, int d, int e, int f);

void func_ov002_022584ac(int a) {
    if (a != 8 && a != 9)
        goto skip;
    Ov002_QueueChangePosition(data_ov002_022cf16c.selectedPlayer,
                              data_ov002_022cf16c.selectedArea + data_ov002_022cf16c.selectedIndex, 0,
                              0, 0, 0);
skip:
    data_ov002_022cf16c.selectionDone = 0;
}
