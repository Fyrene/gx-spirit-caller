#include "game/ov002_effect.h"
#include "../../../src/overlay002/ov002_core.h"


extern int Ov002_CountFreeMonsterZonesFor(Ov002Effect *self, int b0);
extern int Ov002_CountListableCards(int a, int b, int c);

int Ov002_CanReviveWaterDragonMaterials(Ov002Effect *self) {
    if (Ov002_CountFreeMonsterZonesFor(self, self->player) < 3) return 0;
    if (Ov002_CanSpecialSummon(self->player) == 0) return 0;
    if (Ov002_CountListableCards(self->player, self->id, 0x194f) < 2) return 0;
    return Ov002_CountListableCards(self->player, self->id, 0x1950) >= 1;
}
