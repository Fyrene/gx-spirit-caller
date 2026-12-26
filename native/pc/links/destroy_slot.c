#include "trigger_actions.h"

/* Ov002_DestroySlot forwards the trigger itself, not a 32-bit handle.
 * One bit per slot, with a separate halfword for each player. */
int Ov002_DestroySlot(PcTrigger *self, int player, int slot) {
    u32 mask = 1u << (slot + player * 16);
    return (Ov002_DestroySlots(self, mask) & mask) != 0;
}
