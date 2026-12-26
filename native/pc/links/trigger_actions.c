#include "trigger_actions.h"
#include "chain.h"
#include "list_owner.h"
#include "effects/effects.h"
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

extern void Ov002_QueueCommand(u16, u16, u16, u16);
extern void func_ov002_0226b258(int, int);

/* 021d5a08 uses the same protection descriptor as position changes. */
static int func_ov002_021d5a08(PcTrigger *self, int player, int slot,
                               u16 id, u16 kind, u16 amount) {
    ProtectionCard card = {.f0 = self->id, .flag0 = self->side, .field = self->slot};
    if (func_ov002_021c1e44(&card, player, slot))
        return 0;
    Ov002_QueueCommand((player ? 0x8000 : 0) | 54, (u8)slot | ((u8)kind << 8), id, amount);
    return 1;
}

/* Graceful Dice and Skull Dice share the roll. The fit predicate and
 * the modifier command interpret the originating card independently. */
int func_ov002_022157e4(PcTrigger *self) {
    switch (data_ov002_022ce288.result) {
    case 0x80:
        func_ov002_0226b258(self->side, self->slot);
        return 0x7f;
    case 0x7f:
        for (int side = 0; side < 2; ++side)
            for (int slot = 0; slot < 5; ++slot)
                if (func_ov002_0225764c(self, side, slot))
                    func_ov002_021d5a08(self, side, slot, self->id, 2,
                                        (u16)(data_ov002_022cf16c.replyValues[0] * 100));
        return 0;
    default:
        return 0;
    }
}
