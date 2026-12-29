#include "trigger_actions.h"
extern int Ov002_EffectStillFitsSlot(void *arg0, int arg1, int arg2);
extern void Ov002_QueueChangeUncappedCounters(int a, int b, int c);

int Ov002_ResolveEternalDread(void *arg0) {
    int player;
    int i;
    for (i = 0; i < 2; i++) {
        player = gOv002_Duel.turnPlayer ^ i;
        if (Ov002_EffectStillFitsSlot(arg0, player, 10)) {
            Ov002_QueueChangeUncappedCounters(player, 10, 2);
        }
    }
    return 0;
}
