#include "slot_pair.h"
#include "game/ov002_duel.h"

struct node { char pad[8]; u16 arr8[5]; u16 f18; };
struct Slot { u16 side:1; u16 kind:4; u16 number:9; u16 state:2; };
struct Node { char pad[6]; struct { u16 lo:8; u16 hi:8; } count; struct Slot slots[5]; u16 start; };
typedef struct { u16 w0; u16 bit0:1; u16 pad1:13; u16 bit14:1; u16 pad15:1; } S021ff3bc;
struct Self { u16 f0; u16 bit0:1; u16 rest:15; u16 pad[2]; u16 f8; u16 fA; };
struct State { char pad[0x5a8]; int state; int slot; int flag; };
extern struct State gOv002_Chain;

extern u16 Ov002_GetTargetSlot(struct node *, int);
extern int Ov002_IsTargetStillThere(struct Node *, int, int *);
extern int Ov002_EffectStillFitsSlot(void *, int, int);
extern int Ov002_CanActivateSpecialSummonWithFreeZone(S021ff3bc *, int);
extern int Ov002_SlotHasEffect(int, int, int);
extern int Ov002_FindFreeMonsterZone(int);
extern void Ov002_StartSpecialSummonAskPosition(int side, void *p, int c, int d);
extern void Ov002_QueueAddSlotEffect(int arg0, int arg1, unsigned short arg2, int arg3, unsigned short arg4);
extern void Ov002_QueueCommand(u16, u16, u16, u16);
extern void Ov002_BeginEventGroup(void);
extern void Ov002_EndEventGroup(void);
int Ov002_ResolveCombinationAttack(struct Self *self, int arg) {
    int pair = Ov002_GetTargetSlot((struct node *)self, 0);
    int side = (u8)pair;
    int index = ((int)(u16)pair >> 8) & 0xff;
    switch (gOv002_Chain.state) {
    case 0x80:
        if (Ov002_IsTargetStillThere((struct Node *)self, 0, 0) == 0) return 0;
        self->fA = 0;
        Ov002_BeginEventGroup();
        return 0x7f;
    case 0x7f:
        if (Ov002_EffectStillFitsSlot(self, side, index) != 0) {
            pair = Ov002_FindAttachedUnion(side, index, 0);
            side = (u8)pair;
            index = ((int)(u16)pair >> 8) & 0xff;
            if (Ov002_CanActivateSpecialSummonWithFreeZone((S021ff3bc *)self, arg) != 0) {
                gOv002_Chain.flag = Ov002_SlotHasEffect(side, index, 0xfb6);
                gOv002_Chain.slot = Ov002_FindFreeMonsterZone(self->bit0);
                Ov002_StartSpecialSummonAskPosition(side, &gOv002_Duel.players[side & 1].slots[index], 1, 0);
                return 0x7e;
            }
        }
        return 0x7d;
    case 0x7e:
        if (gOv002_Chain.flag != 0)
            Ov002_QueueAddSlotEffect(self->bit0, gOv002_Chain.slot, 0xfb6, 2, 0);
        return 0x7f;
    case 0x7d:
        if (gOv002_Duel.players[side & 1].slots[index].card.id != 0)
            Ov002_QueueCommand((u16)((side ? 0x8000 : 0) | 0x1b), (u16)index, 0, 0);
        Ov002_EndEventGroup();
        return 0;
    default: return 0;
    }
}

#include "adapter.h"

GX_CONTEXT_FLAG(Ov002_ResolveCombinationAttack)
