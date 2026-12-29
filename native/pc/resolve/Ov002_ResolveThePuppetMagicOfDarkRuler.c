#include "game/ov002_duel.h"

struct Self { u16 id; u16 side:1; u16 rest:15; u16 f4; u16 low:8; u16 count:8; u16 masks[2]; u16 cost; u16 saved; };
struct State { char pad[0x5a8]; int state; int count; };
struct Node0223def4 { char pad[8]; u16 arr8[5]; u16 f18; };
typedef struct { u16 w0; u16 bit0:1; u16 pad1:13; u16 bit14:1; u16 pad15:1; } S021ff3bc;
struct Self0220e650;
extern struct State gOv002_Chain;

extern unsigned int Card_GetLevel(int id);
extern void Ov002_ShowPrompt(int a, int b);
extern int Ov002_FindCard(int key);
extern int Ov002_CanSpecialSummonFromGrave(int a, int b, int c);
extern int Ov002_GetSlotLevel(int player, int slot);
extern int Ov002_CanSpecialSummon(int a);
extern void Ov002_QueueShowTargetSlot(int arg0, int arg1);
extern int Ov002_RemoveSlotsFromPlay(void *a, int b, int c);
extern int Ov002_EffectFitsUnmarkedSlot(void *arg0, int arg1, int arg2);
extern int Ov002_CanActivateSpecialSummonWithFreeZone(S021ff3bc *p, int unused1);
extern int Ov002_TrySummonSingleGraveTarget(struct Self0220e650 *self);
extern int Ov002_GetTargetCopy(struct Node0223def4 *self, int idx);
extern int Ov002_CountFittingSlots(void *self);
extern int Ov002_CountSlotsWhere(void *self, int (*fn)());
#include "links/slot_selection.h"
extern int Ov002_IsTargetPicked(void);
int Ov002_ResolveThePuppetMagicOfDarkRuler(struct Self *self, int unused1) {
    int key;
    int side;
    int slot;
    int packed;
    unsigned int kind;
    unsigned int index;
    switch (gOv002_Chain.state) {
    case 0x80:
        if (Ov002_CanSpecialSummon(self->side) == 0) return 0;
        if (self->count == 1) {
            key = Ov002_GetTargetCopy((void *)self, 0);
            packed = Ov002_FindCard(key);
            kind = ((u16)packed >> 8) & 0xff;
            index = (u16)((u32)packed >> 16);
            if (kind == 0xe && Ov002_CanSpecialSummonFromGrave(self->side, self->side, index) != 0) {
                self->cost = Card_GetLevel(gOv002_Duel.records[key].id);
                self->saved = self->masks[0];
                if (Ov002_CountFittingSlots(self) != 0) return 0x7f;
            }
        }
        return 0;
    case 0x7f:
        self->masks[1] = 0;
        self->masks[0] = 0;
        Ov002_ShowPrompt(self->side, 0x46);
        return 0x7e;
    case 0x7e:
        if (Ov002_CountSlotsWhere(self, Ov002_EffectFitsUnmarkedSlot) == 0) return 0x7c;
        Ov002_StartSlotSelection(self->side, self->id, Ov002_EffectFitsUnmarkedSlot);
        return 0x7d;
    case 0x7d:
        if (Ov002_IsTargetPicked() != 0) {
            side = gOv002_Duel.selectedPlayer;
            slot = gOv002_Duel.selectedArea + gOv002_Duel.selectedIndex;
            self->masks[side] |= 1 << slot;
            self->cost -= Ov002_GetSlotLevel(side, slot);
            Ov002_QueueShowTargetSlot(side, slot);
            if (--gOv002_Chain.count != 0) return 0x7e;
            return 0x7c;
        }
        return 0x7e;
    case 0x7c:
        Ov002_RemoveSlotsFromPlay(self,
                                  self->masks[0] | (self->masks[1] << 16), 0);
        return 0x7b;
    case 0x7b:
        if (Ov002_CanActivateSpecialSummonWithFreeZone((S021ff3bc *)self, unused1) != 0) {
            self->masks[0] = self->saved;
            Ov002_TrySummonSingleGraveTarget((struct Self0220e650 *)self);
        }
        break;
    }
    return 0;
}

#include "adapter.h"

GX_CONTEXT_FLAG(Ov002_ResolveThePuppetMagicOfDarkRuler)
