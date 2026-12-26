/* Ov002_ChooseFlint: guard chain -- bail -1 if Ov002_FindFreeSpellZone(self->b0)
 * is -1, bail -1 if Ov002_CountFittingSlots(self) is 0, else tail-call
 * func_ov002_0223f684(self, b). */
#include "../../../src/overlay002/ov002_core.h"
extern int Ov002_FindFreeSpellZone(int a);
extern int Ov002_CountFittingSlots(void *self);
extern int func_ov002_0223f684(void *self, void *b);

int Ov002_ChooseFlint(struct Ov002Self *self, void *b) {
    if (Ov002_FindFreeSpellZone(self->b0) == -1) return -1;
    if (Ov002_CountFittingSlots(self) == 0) return -1;
    return func_ov002_0223f684(self, b);
}

#include "adapter.h"
GX_RECORDS(Ov002_ChooseFlint, 0)
