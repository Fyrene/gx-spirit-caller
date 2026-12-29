#include "game/ov002_duel.h"

#include "trigger_actions.h"

extern int Ov002_EffectStillFitsSlot(void *arg0, int arg1, int arg2);
int Ov002_ResolveSwitchFittingPositions(PcTrigger *self) {
    int side;
    for (int j, i = 0; i < 2; i++) {
        side = gOv002_Duel.turnPlayer ^ i;
        for (j = 0; j < 5; j++) {
            if (Ov002_EffectStillFitsSlot(self, side, j)) {
                Ov002_TryChangePosition(self, side, j, 0, 0);
            }
        }
    }
    return 0;
}
