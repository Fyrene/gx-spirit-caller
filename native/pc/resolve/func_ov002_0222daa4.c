struct A0_t {
    unsigned short field_0;
    unsigned short bit0 : 1;
    unsigned short rest : 15;
};

extern int Ov002_EffectStillFitsSlot(struct A0_t *a0, int a1, int a2);
extern int Ov002_SlotHasEffect(int a0, int a1, int a2);
extern int Ov002_TryAddSlotEffect(struct A0_t *a0, int a1, int a2, unsigned short a3, unsigned short a4, unsigned short a5);
extern void Ov002_AddPlayerEffect(int bit, int f0, int a, int b);

int Ov002_ResolveApplyToFittingSlotsAndPlayer(struct A0_t *a0) {
    int i, j;

    for (i = 0; i < 2; i++) {
        for (j = 0; j < 5; j++) {
            if (Ov002_EffectStillFitsSlot(a0, i, j) == 0) {
                continue;
            }
            if (Ov002_SlotHasEffect(i, j, a0->field_0) != 0) {
                continue;
            }
            Ov002_TryAddSlotEffect(a0, i, j, a0->field_0, 2, 0);
        }
    }
    Ov002_AddPlayerEffect(a0->bit0, a0->field_0, 1, 0);
    return 0;
}

#include "adapter.h"

GX_TRIGGER(Ov002_ResolveApplyToFittingSlotsAndPlayer)
