#include "game/ov002_effect.h"
/* Ov002_ChooseFlint: guard chain -- bail -1 if Ov002_FindFreeSpellZone(self->player)
 * is -1, bail -1 if Ov002_CountFittingSlots(self) is 0, else tail-call
 * Ov002_ChooseFieldTarget(self, b). */
#include "../../../src/overlay002/ov002_core.h"
extern int Ov002_FindFreeSpellZone(int a);
extern int Ov002_ChooseFieldTarget(void *self, void *b);

int Ov002_ChooseFlint(Ov002Effect *self, void *b) {
    if (Ov002_FindFreeSpellZone(self->player) == -1) return -1;
    if (Ov002_CountFittingSlots(self) == 0) return -1;
    return Ov002_ChooseFieldTarget(self, b);
}

#include "adapter.h"
GX_RECORDS(Ov002_ChooseFlint, 0)
