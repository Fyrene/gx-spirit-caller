#include "trigger_actions.h"
#include "battle/move.h"
#include "effects/effects.h"

extern u32 Ov002_MoveSlotsByEffect(Card021c1e44 *, u32, int, int);
extern void func_ov002_021e2b3c(void);
extern void func_ov002_021e2c5c(void);

/* Only the effect descriptor is read by the move and protection tests.
 * The original 32-bit slot mask is not an address. */
u32 pc_move_trigger_slots(PcTrigger *self, u32 mask, int kind, int flags) {
    Card021c1e44 effect = {.f0 = self->id, .flag0 = self->side, .field = self->slot,
                          .flag14 = self->flag14, .flag4 = self->flag4};
    return Ov002_MoveSlotsByEffect(&effect, mask, kind, flags);
}

u32 Ov002_DestroySlots(PcTrigger *self, u32 mask) {
    return pc_move_trigger_slots(self, mask, 14, 2);
}

int func_ov002_0220e75c(PcTrigger *self) {
    Ov002_DestroySlots(self, Ov002_GetFittingSlots(self));
    return 0;
}

int func_ov002_022123fc(PcTrigger *self) {
    u32 mask = 0;
    for (int i = 0; i < 2; i++) {
        int out;
        if (Ov002_IsTargetStillThere(self, i, &out)) {
            int lo = out & 0xff;
            int hi = ((u16)out >> 8) & 0xff;
            if (func_ov002_0225764c(self, lo, hi))
                mask |= 1u << (hi + (lo << 4));
        }
    }
    Ov002_DestroySlots(self, mask);
    return 0;
}

int Ov002_ResolveGrandConvergence(PcTrigger *self) {
    func_ov002_021e2b3c();
    Ov002_DealEffectDamage(self, 1 - self->side, 0x12c);
    Ov002_DestroySlots(self, func_ov002_02257750(self, pc_slot_tests[Fit_func_ov002_021e961c]));
    func_ov002_021e2c5c();
    return 0;
}

int Ov002_ResolveBlastHeldByATribute(PcTrigger *self) {
    func_ov002_021e2b3c();
    int r = Ov002_GetFittingSlots(self);
    if (Ov002_DestroySlots(self, r))
        Ov002_DealEffectDamage(self, 1 - self->side, 0x3e8);
    func_ov002_021e2c5c();
    return 0;
}

/* The source-free removal uses the same descriptor as a tribute.
 * Restore the original ID before returning to the active chain. */
int Ov002_SendSlotWithoutSourceId(PcTrigger *self, int side, int slot) {
    u32 mask = 1u << (slot + side * 16);
    u16 saved = self->id;
    self->id = 0;
    int moved = (pc_move_trigger_slots(self, mask, 14, 0) & mask) != 0;
    self->id = saved;
    return moved;
}
