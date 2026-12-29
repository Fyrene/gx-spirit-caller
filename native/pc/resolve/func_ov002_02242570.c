#include "duel_trigger.h"
#include "adapter.h"

extern int Ov002_CountCopyEffects(int copy, int id);
extern int Ov002_ChooseFieldTarget(PcTrigger *self, PcTrigger *previous);

int Ov002_ChooseFieldTargetAfterThreeEffects(PcTrigger *self, PcTrigger *previous) {
    int r = Ov002_CountCopyEffects(self->copy, self->id);
    if (r < 3) return 1;
    return Ov002_ChooseFieldTarget(self, previous);
}

GX_RECORDS(Ov002_ChooseFieldTargetAfterThreeEffects, 0)
