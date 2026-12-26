#include "trigger_actions.h"
#include "chain.h"
#include <stddef.h>
#include <string.h>

extern u16 data_ov002_022ce720[128];
extern int Ov002_QueueChangePosition(int, int, int, int, int, int);
extern void Ov002_QueueLoseLifePointsAsCost(int, int);

_Static_assert(offsetof(PcTrigger, target_slots) == 8 && offsetof(PcTrigger, extra) == 18,
               "trigger target fields");
int Ov002_IsTargetStillThere(PcTrigger *self, int idx, int *out) {
    return idx >= 0 && pc_target_present(&data_ov002_022cf16c, self, idx, out, data_ov002_022ce720);
}

/* The protection check consumes only the first two halfwords. */
typedef struct {
    u16 f0;
    u16 flag0:1, field:5, :10;
} ProtectionCard;
extern int func_ov002_021c1e44(ProtectionCard *, int, int);

int Ov002_TryChangePosition(PcTrigger *self, int player, int idx, int active, int limit) {
    ProtectionCard card = {.f0 = self->id, .flag0 = self->side, .field = self->slot};
    if (func_ov002_021c1e44(&card, player, idx))
        return 0;
    return Ov002_QueueChangePosition(player, idx, active, limit, self->id, player != self->side);
}

/* Exact six-byte input of the existing cost calculator, including the
 * owner inversion bit and card copy. No pointer is encoded in a word. */
typedef struct {
    u16 id;
    u16 side:1, unused:5, kind:6, state:2, owner:1, pad:1;
    u16 u0:6, index:9, u1:1;
} CostCard;
extern int func_ov002_021f3458(CostCard *);
_Static_assert(sizeof(CostCard) == 6 && offsetof(PcTrigger, rest) == 6, "cost prefix");

int func_ov002_021f49d0(PcTrigger *self) {
    CostCard card;
    memcpy(&card, self, sizeof card);
    int cost = func_ov002_021f3458(&card);
    Ov002_QueueLoseLifePointsAsCost(self->side ^ self->flag14, cost);
    return 1;
}
