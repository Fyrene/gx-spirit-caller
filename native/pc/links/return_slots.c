#include "trigger_actions.h"

int Ov002_ReturnSlotToHand(PcTrigger *self, int player, int slot) {
    u32 mask = 1u << (slot + player * 16);
    return (pc_move_trigger_slots(self, mask, 11, 0) & mask) != 0;
}

int Ov002_ReturnSlotToDeck(PcTrigger *self, int player, int slot) {
    u32 mask = 1u << (slot + player * 16);
    return (pc_move_trigger_slots(self, mask, 13, 0) & mask) != 0;
}

/* Mask versions take a trigger, unlike the lower-level descriptor API. */
u32 Ov002_ReturnSlotsToHand(PcTrigger *self, u32 mask) {
    return pc_move_trigger_slots(self, mask, 11, 0);
}

u32 Ov002_SendSlotsToGrave(PcTrigger *self, u32 mask) {
    return pc_move_trigger_slots(self, mask, 14, 0);
}

int func_ov002_021de598(PcTrigger *self, int side, int slot) {
    if ((unsigned)slot > 10) return 0;
    u32 mask = 1u << (slot + side * 16);
    return (pc_move_trigger_slots(self, mask, 14, 10) & mask) != 0;
}
