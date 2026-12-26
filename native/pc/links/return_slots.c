#include "trigger_actions.h"

int Ov002_ReturnSlotToHand(PcTrigger *self, int player, int slot) {
    u32 mask = 1u << (slot + player * 16);
    return (pc_move_trigger_slots(self, mask, 11, 0) & mask) != 0;
}

int Ov002_ReturnSlotToDeck(PcTrigger *self, int player, int slot) {
    u32 mask = 1u << (slot + player * 16);
    return (pc_move_trigger_slots(self, mask, 13, 0) & mask) != 0;
}
