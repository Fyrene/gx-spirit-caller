#include "rope.h"
#include "adapter.h"
#include "activate/checks.h"

extern void func_ov002_021e2b3c(void);
extern void func_ov002_021e2c5c(void);
extern int Ov002_CountFreeMonsterZones(int side);
extern int Ov002_FindInGrave(int side, int key);
extern int func_ov002_021c33e4(int player, int owner, int slot);
extern void func_ov002_0227adb8(int side, void *card, int mode, int effect);

int Ov002_ResolveRopeOfLife(PcTrigger *self, PcTrigger *previous)
{
    LegacyEvents *events = &data_ov002_022ce288;
    int side = self->side;
    switch (events->result) {
    case 0x80:
        if (!check_func_ov002_021ff3bc(self, previous))
            return 0;
        func_ov002_021e2b3c();
        events->target = 0;
        return 0x7f;
    case 0x7f: {
        unsigned count = rope_count(self->target_base);
        if ((unsigned)events->target >= count || !Ov002_CountFreeMonsterZones(side))
            return 0x7e;
        RopeKeys keys;
        memcpy(keys.key, (const unsigned char *)self + ROPE_OFFSET, count * sizeof(u16));
        int slot = Ov002_FindInGrave(side, keys.key[events->target]);
        if (slot >= 0 && func_ov002_021c33e4(side, side, slot))
            func_ov002_0227adb8(side, &data_ov002_022cf16c.players[side].grave[slot],
                                1, (int)((u32)self->id << 16));
        ++events->target;
        return 0x7f;
    }
    case 0x7e:
        func_ov002_021e2c5c();
        return 0;
    default:
        return 0;
    }
}

GX_RECORDS(Ov002_ResolveRopeOfLife, 0)
