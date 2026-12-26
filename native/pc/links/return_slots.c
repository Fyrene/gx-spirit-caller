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

/* Both the stack trigger for a cost and a chain link for an effect
 * use the same prefix. Keep the pointer intact down to the move. */
int Ov002_TributeSlot(PcTrigger *self, int player, int slot) {
    u32 mask = 1u << (slot + player * 16);
    return (pc_move_trigger_slots(self, mask, 14, 0x1000) & mask) != 0;
}

void func_ov002_021deb28(int player, int slot) {
    PcTrigger cost = {.side = player};
    Ov002_TributeSlot(&cost, player, slot);
}

int Ov002_SendSlotToGrave(PcTrigger *self, int player, int slot) {
    u32 mask = 1u << (slot + player * 16);
    return (Ov002_SendSlotsToGrave(self, mask) & mask) != 0;
}

int func_ov002_021ded54(PcTrigger *self, int player, int slot, int other, int dest) {
    u32 mask = 1u << (slot + player * 16);
    return (pc_move_trigger_slots(self, mask, dest, player != other ? 0x40000 : 0) & mask) != 0;
}
