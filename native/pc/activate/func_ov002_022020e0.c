struct Ov002SelfLocal { unsigned short f0; unsigned short b0 : 1; };

extern int Ov002_CanSpecialSummon(int a);
extern int Ov002_CountFreeMonsterZonesFor(struct Ov002SelfLocal *self, int i);
extern int Ov002_CountListableCards(int i, int f0, int zero);

int func_ov002_022020e0(struct Ov002SelfLocal *self, int unused1) {
    (void)unused1;
    int i;
    if (Ov002_CanSpecialSummon(self->b0) == 0) {
        return 0;
    }
    for (i = 0; i < 2; i++) {
        if (Ov002_CountFreeMonsterZonesFor(self, i) == 0) {
            return 0;
        }
        if (Ov002_CountListableCards(i, self->f0, 0) == 0) {
            return 0;
        }
    }
    return 1;
}

#include "checks.h"

int check_func_ov002_022020e0(void *card, void *context)
{
    return func_ov002_022020e0(card, context != 0);
}
