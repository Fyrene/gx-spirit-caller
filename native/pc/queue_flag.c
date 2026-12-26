#include "command_queue.h"

extern void Ov002_WriteSlotFlag(int side, int slot, int bit, int value);
extern void Ov002_QueueCommand(u16 code, u16 kind, u16 id, u16 flags);

void Ov002_QueueSetSlotFlag(int side, int slot, int bit, int value)
{
    const Ov002Slot *card=&data_ov002_022cf16c.players[side&1].slots[slot];
    if ((u32)value!=((card->flags>>bit)&1u)) {
        Ov002_WriteSlotFlag(side,slot,bit,value);
        Ov002_QueueCommand((side ? 0x8000 : 0) | 0x2a,slot,bit,value);
    }
}
