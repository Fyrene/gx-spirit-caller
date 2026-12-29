#include "game/ov002_duel.h"

struct Self { u16 id; u16 player:1; u16 :15; u16 pad[2]; u16 masks[2]; u16 value; };
struct node;
struct Node;
struct State { char pad[0x5a8]; int step; int count; };
extern struct State gOv002_Chain;

extern int gOv002_PlayerTypes[];
extern int Ov002_IsTargetStillThere(struct Node *self, int idx, int *out);
extern u16 Ov002_GetTargetSlot(struct node *arg0, int arg1);
extern int Ov002_EffectStillFitsSlot(void *arg0, int arg1, int arg2);
extern int Ov002_GetSlotLevel(int player, int slot);
extern int Ov002_CountSlotsWhere(void *self, int (*fn)());
extern int Ov002_EffectFitsUnmarkedSlot(void *arg0, int arg1, int arg2);
extern void Ov002_ShowPrompt(int a, int b);
extern int Ov002_AskYesNo(int x);
#include "links/slot_selection.h"
extern int Ov002_IsTargetPicked(void);
extern void Ov002_QueueShowTargetSlot(int arg0, int arg1);
extern int Ov002_ReturnSlotsToHand(void *a, int b);
int Ov002_ResolveTailSwipe(struct Self *self) {
    switch (gOv002_Chain.step) {
    case 0x80: {
        unsigned int result;
        unsigned short half;
        int a, b;
        if (Ov002_IsTargetStillThere((struct Node *)self, 0, 0) != 0) {
            result = Ov002_GetTargetSlot((struct node *)self, 0);
            a = result & 0xff;
            half = (unsigned short)result;
            b = (half >> 8) & 0xff;
            if (Ov002_EffectStillFitsSlot(self, a, b) != 0) {
                self->masks[1] = 0;
                self->masks[0] = 0;
                self->value = Ov002_GetSlotLevel(a, b);
                gOv002_Chain.count = 0;
                return 0x7f;
            }
        }
        return 0;
    }
    case 0x7f:
        if (Ov002_CountSlotsWhere(self, Ov002_EffectFitsUnmarkedSlot) == 0) return 0x7c;
        if (gOv002_Chain.count == 0) {
            Ov002_ShowPrompt(self->player, 0x61);
            gOv002_Duel.dialogResult = 1;
        } else {
            if (gOv002_PlayerTypes[self->player] == 1) gOv002_Duel.dialogResult = 1;
            else Ov002_AskYesNo(0x75);
        }
        return 0x7e;
    case 0x7e:
        if (gOv002_Duel.dialogResult == 0) return 0x7c;
        Ov002_StartSlotSelection(self->player, self->id, Ov002_EffectFitsUnmarkedSlot);
        return 0x7d;
    case 0x7d:
        if (Ov002_IsTargetPicked() != 0) {
            int side = gOv002_Duel.selectedPlayer;
            int index = gOv002_Duel.selectedArea + gOv002_Duel.selectedIndex;
            self->masks[side] |= 1 << index;
            Ov002_QueueShowTargetSlot(side, index);
            gOv002_Chain.count++;
            return gOv002_Chain.count < 2 ? 0x7f : 0x7c;
        }
        return 0x7f;
    case 0x7c:
        Ov002_ReturnSlotsToHand(self, self->masks[0] | (self->masks[1] << 16));
        return 0;
    }
    return 0;
}

#include "adapter.h"

GX_TRIGGER(Ov002_ResolveTailSwipe)
