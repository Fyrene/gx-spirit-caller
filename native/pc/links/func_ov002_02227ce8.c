#include "trigger_actions.h"

extern int Ov002_EffectStillFitsSlot(void *a, int b, int c);
extern void Ov002_QueueChangeCappedCounters(int a, int b, int c);

int Ov002_ResolveAddCountersToFittingSlots(void *a) {
    int k;
    int j;
    int i;
    for (i = 0; i < 2; i++) {
        k = gOv002_Duel.turnPlayer ^ i;
        for (j = 0; j <= 10; j++) {
            if (Ov002_EffectStillFitsSlot(a, k, j) != 0) {
                Ov002_QueueChangeCappedCounters(k, j, 1);
            }
        }
    }
    return 0;
}
