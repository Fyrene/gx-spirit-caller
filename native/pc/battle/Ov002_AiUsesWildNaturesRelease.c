#include "ai.h"
extern unsigned data_ov002_022cd524[];
extern int Ov002_GetSlotDefense(int a, int b);

int Ov002_AiUsesWildNaturesRelease(PcAiCard *arg0, PcAiCard *other) {
    (void)other;
    int i;

    for (i = 0; i <= 4; i++) {
        if (Ov002_EffectFitsSlot(arg0, arg0->side, i) != 0 && data_ov002_022cd524[121 + i] > 1) {
            if (Ov002_GetSlotDefense(arg0->side, i) != 0)
                return 1;
        }
    }
    return 0;
}
