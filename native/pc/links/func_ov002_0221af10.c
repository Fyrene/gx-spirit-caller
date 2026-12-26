#include "game/ov002_duel.h"

#include "trigger_actions.h"

extern int func_ov002_0225764c(void *arg0, int arg1, int arg2);
int func_ov002_0221af10(PcTrigger *self) {
    int side;
    for (int j, i = 0; i < 2; i++) {
        side = data_ov002_022cf16c.turnPlayer ^ i;
        for (j = 0; j < 5; j++) {
            if (func_ov002_0225764c(self, side, j)) {
                Ov002_TryChangePosition(self, side, j, 0, 0);
            }
        }
    }
    return 0;
}
