#include "command_queue.h"
#include <string.h>
#include <stddef.h>

extern void Ov002_WriteSlotFlag(int side, int slot, int bit, int value);
extern void Ov002_QueueCommand(u16 code, u16 kind, u16 id, u16 flags);

void Ov002_QueueSetSlotFlag(int side, int slot, int bit, int value)
{
    const Ov002Player *row = &data_ov002_022cf16c.players[side&1];
    if ((unsigned)slot > 16 || (unsigned)bit >= 32) return;
    /* 022555a4 can forward a FindCard tag. Read the word after
     * movement, at the same byte offset as Ov002_WriteSlotFlag. */
    size_t off = offsetof(Ov002Player, slots) + slot * sizeof(Ov002Slot)
               + offsetof(Ov002Slot, flags);
    u32 flags;
    memcpy(&flags, (const unsigned char *)row + off, sizeof flags);
    if ((u32)value!=((flags>>bit)&1u)) {
        Ov002_WriteSlotFlag(side,slot,bit,value);
        Ov002_QueueCommand((side ? 0x8000 : 0) | 0x2a,slot,bit,value);
    }
}
