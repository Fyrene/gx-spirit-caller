#include "duel_trigger.h"
#include "adapter.h"

extern int func_ov002_021b4254(int copy, int id);
extern int func_ov002_0223f684(PcTrigger *self, PcTrigger *previous);

int func_ov002_02242570(PcTrigger *self, PcTrigger *previous) {
    int r = func_ov002_021b4254(self->copy, self->id);
    if (r < 3) return 1;
    return func_ov002_0223f684(self, previous);
}

GX_RECORDS(func_ov002_02242570, 0)
