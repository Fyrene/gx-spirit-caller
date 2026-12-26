#include "links/trigger_actions.h"

int Ov002_RemoveSlotsFromPlay(PcTrigger *effect, u32 mask, int flags) {
    return pc_move_trigger_slots(effect, mask, 15, flags);
}

int Ov002_RemoveSlotFromPlay(PcTrigger *effect, int player, int slot, int flags) {
    u32 mask = 1u << (slot + player * 16);
    return (pc_move_trigger_slots(effect, mask, 15, flags) & mask) != 0;
}

extern int Ov002_QueueMoveCopyDeckToHand(int, Ov002CardWord *, int);

int Ov002_AddDeckCardToHand(int player, Ov002CardWord *card) {
    return Ov002_QueueMoveCopyDeckToHand(player, card, 1);
}
