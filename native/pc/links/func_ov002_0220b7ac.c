#include "../../../src/overlay002/ov002_core.h"


extern int Ov002_CountFreeMonsterZonesFor(struct Ov002Self *self, int b0);
extern int Ov002_CountListableCards(int a, int b, int c);

int func_ov002_0220b7ac(struct Ov002Self *self) {
    if (Ov002_CountFreeMonsterZonesFor(self, self->b0) < 3) return 0;
    if (Ov002_CanSpecialSummon(self->b0) == 0) return 0;
    if (Ov002_CountListableCards(self->b0, self->f0, 0x194f) < 2) return 0;
    return Ov002_CountListableCards(self->b0, self->f0, 0x1950) >= 1;
}
