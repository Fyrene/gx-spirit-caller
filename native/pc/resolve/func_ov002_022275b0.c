#include "card_stats.h"
typedef unsigned short u16;
typedef unsigned char u8;
struct Self { u16 id; u16 side:1; u16 rest:15; };
struct node { char pad[8]; u16 arr8[5]; u16 f18; };
struct Slot { u16 side:1; u16 kind:4; u16 number:9; u16 state:2; };
struct Node { char pad[6]; struct { u16 lo:8; u16 hi:8; } count; struct Slot slots[5]; u16 start; };
struct State { char pad[0x5a8]; int state, slot; };
struct Command { unsigned id:13; unsigned side:1; unsigned rest:18; };
extern struct State gOv002_Chain;
extern int Ov002_CountFreeMonsterZones(int);
extern int Ov002_FindFreeMonsterZone(int);
extern int Ov002_CanSpecialSummon(int a);
extern int Ov002_IsSummonTypeAllowed(int, int);
extern int Ov002_IsSummonAttributeValueAllowed(int, int);
extern void Ov002_QueueAddSlotEffect(int arg0, int arg1, unsigned short arg2, int arg3, unsigned short arg4);
extern u16 Ov002_GetTargetSlot(struct node *, int);
extern int Ov002_IsTargetStillThere(struct Node *, int, int *);
extern int Ov002_EffectStillFitsSlot(void *, int, int);
extern void Ov002_StartSpecialSummonAskPosition(int side, void *p, int c, int d);
int Ov002_ResolveSummonUsingTargetStats(struct Self *self) {
    switch (gOv002_Chain.state) {
    case 0x80: {
        int pair, side, index;
        Ov002CardStats card;

        if (Ov002_CountFreeMonsterZones(self->side) == 0) return 0;
        if (Ov002_CanSpecialSummon(self->side) == 0) return 0;
        if (Ov002_IsTargetStillThere((struct Node *)self, 0, 0) != 0) {
            pair = Ov002_GetTargetSlot((struct node *)self, 0);
            side = (u8)pair;
            index = ((int)(u16)pair >> 8) & 0xff;
            if (Ov002_EffectStillFitsSlot(self, side, index) != 0) {
                Ov002_ComputeCardStats(side, index, &card);
                if (Ov002_IsSummonAttributeValueAllowed(self->side, card.unk08) != 0 &&
                    Ov002_IsSummonTypeAllowed(self->side, card.kind) != 0) {
                    struct Command cmd = {0};
                    cmd.id = 0x1608;
                    cmd.side = self->side;
                    gOv002_Chain.slot = Ov002_FindFreeMonsterZone(self->side);
                    Ov002_StartSpecialSummonAskPosition(self->side, &cmd, 1, (self->id << 16) | 1);
                    return 0x7f;
                }
            }
        }
        break;
    }
    case 0x7f: {
        Ov002CardStats card;
        int pair, val;
        pair = Ov002_GetTargetSlot((struct node *)self, 0);
        Ov002_ComputeCardStats((u8)pair, ((int)(u16)pair >> 8) & 0xff, &card);
        Ov002_QueueAddSlotEffect(self->side, gOv002_Chain.slot, 0x1608, 5, (u16)((u8)((u8)(card.unk08 & 15) | ((u8)(card.unk10 & 15) << 4)) | ((u8)card.kind << 8)));
        val = card.attack;
        if (val > 0xffff) val = 0xffff;
        Ov002_QueueAddSlotEffect(self->side, gOv002_Chain.slot, 0x1608, 5, (u16)val);
        val = card.defense;
        if (val > 0xffff) val = 0xffff;
        Ov002_QueueAddSlotEffect(self->side, gOv002_Chain.slot, 0x1608, 5, (u16)val);
        break;
    }
    }
    return 0;
}


#include "adapter.h"

GX_TRIGGER(Ov002_ResolveSummonUsingTargetStats)
