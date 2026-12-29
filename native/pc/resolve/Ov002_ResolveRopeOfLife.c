#include "rope.h"
#include "adapter.h"
#include "activate/checks.h"

extern void Ov002_BeginEventGroup(void);
extern void Ov002_EndEventGroup(void);
extern int Ov002_CountFreeMonsterZones(int side);
extern int Ov002_FindInGrave(int side, int key);
extern int Ov002_CanSpecialSummonFromGrave(int player, int owner, int slot);
extern void Ov002_StartSpecialSummonAskPosition(int side, void *card, int mode, int effect);

int Ov002_ResolveRopeOfLife(PcTrigger *self, PcTrigger *previous)
{
    LegacyEvents *events = &gOv002_Chain;
    int side = self->side;
    switch (events->result) {
    case 0x80:
        if (!check_Ov002_CanActivateSpecialSummonWithFreeZone(self, previous))
            return 0;
        Ov002_BeginEventGroup();
        events->target = 0;
        return 0x7f;
    case 0x7f: {
        unsigned count = rope_count(self->target_base);
        if ((unsigned)events->target >= count || !Ov002_CountFreeMonsterZones(side))
            return 0x7e;
        RopeKeys keys;
        memcpy(keys.key, (const unsigned char *)self + ROPE_OFFSET, count * sizeof(u16));
        int slot = Ov002_FindInGrave(side, keys.key[events->target]);
        if (slot >= 0 && Ov002_CanSpecialSummonFromGrave(side, side, slot))
            Ov002_StartSpecialSummonAskPosition(side, &gOv002_Duel.players[side].grave[slot],
                                1, (int)((u32)self->id << 16));
        ++events->target;
        return 0x7f;
    }
    case 0x7e:
        Ov002_EndEventGroup();
        return 0;
    default:
        return 0;
    }
}

GX_RECORDS(Ov002_ResolveRopeOfLife, 0)
