#include "duel_trigger.h"
#include <stdlib.h>
#include "adapter.h"

extern void Ov002_QueueSetSlotCounter(int, int, int);
extern void Ov002_AddPlayerEffect(int, int, int, int);

/* EUR 0221e194. The original local view declares entries[1], but the
 * zone selectors store multiple pairs in the shared trigger array. */
int Ov002_ResolveBlockSelectedZones(PcTrigger *self) {
    int player = self->side;
    int idx = self->slot;
    Ov002CardWord *row = &gOv002_Duel.players[player].slots[idx].card;
    if (self->index != row->index * 2 + row->player)
        return 0;
    if (self->target_base > sizeof self->target_slots / sizeof self->target_slots[0])
        abort();
    u32 mask = 0;
    for (int i = 0; i < self->target_base; ++i) {
        u16 entry = self->target_slots[i];
        u8 hi = entry >> 8;
        u8 lo = entry & 0xff;
        if (self->id == 0x1aa9)
            lo = 1;
        if (hi >= 16 || lo > 1)
            abort();
        mask |= 1u << (hi + (lo << 4));
    }
    Ov002_QueueSetSlotCounter(player, idx, mask);
    u16 packed = (u8)player | ((u8)idx << 8);
    Ov002_AddPlayerEffect(player, packed, 6, 0);
    return 0;
}

GX_TRIGGER(Ov002_ResolveBlockSelectedZones)
