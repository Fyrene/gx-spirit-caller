#include "game/ov002_duel.h"

struct Self { u16 f0; u16 b0:1; u16 rest:15; };
typedef struct { char pad0[2]; unsigned short bit0:1; unsigned short pad1:15; } S021ef92c;
struct State { char pad[0x5a8]; int state; int index; };
extern struct State gOv002_Chain;

extern int gOv002_PlayerTypes[];
extern void Ov002_ShowPrompt(int a, int b);
extern int Ov002_AskYesNo(int x);
extern int Ov002_CanSpecialSummon(int a);
#include "links/slot_selection.h"
extern int Ov002_CountSlotsWhere(void *, PcFit *);
extern int Ov002_DestroySlot(void *arg0,int arg1,int arg2);
extern int Ov002_TributeSlot(void *a,int b,int c);
extern int pc_request_reference(int (*)(int, int, int));
extern int Ov002_GetOwnListableHandAction(int a,int b,int c);
extern int Ov002_ListCards(int ctx,int card_id,int arg2);
extern int Ov002_CountFittingSlots(void *self);
extern void Ov002_StartKind7LocalSelection(int arg0);
extern int Ov002_IsTargetPicked(void);
extern void Ov002_StartSpecialSummonAskPosition(int side, void *p, int c, int d);
extern void Ov002_AiPickTarget(int a,int b,int (*c)(int,int,int));
int Ov002_ResolveMagicalDimension(struct Self *self) {
    unsigned int i;
    unsigned int count;
    switch (gOv002_Chain.state) {
    case 0x80:
        if (Ov002_CanSpecialSummon(self->b0) == 0) return 0;
        if (Ov002_CountFittingSlots(self) == 0) return 0;
        count = gOv002_Duel.players[self->b0 & 1].handCount;
        for (i = 0; i < count; i++) {
            if (Ov002_ListCards(self->b0,self->f0,i) != 0) return 0x7f;
            count = gOv002_Duel.players[self->b0 & 1].handCount;
        }
        return 0;
    case 0x7f:
        Ov002_ShowPrompt(self->b0,0x12);
        Ov002_StartKind10SlotSelection(self->b0, 1, fit_Ov002_FitsSlotMagicalDimension);
        return 0x7e;
    case 0x7e:
        if (Ov002_IsTargetPicked() == 0) return 0x7f;
        Ov002_TributeSlot(self,gOv002_Duel.selectedPlayer,
                          gOv002_Duel.selectedArea + gOv002_Duel.selectedIndex);
        return 0x7d;
    case 0x7d:
        if (gOv002_PlayerTypes[self->b0] == 1) {
            Ov002_AiPickTarget(self->b0,self->f0,Ov002_GetOwnListableHandAction);
        } else {
            Ov002_ShowPrompt(self->b0,0x11e);
            Ov002_StartKind7LocalSelection(pc_request_reference(Ov002_GetOwnListableHandAction));
        }
        return 0x7c;
    case 0x7c:
        if (Ov002_IsTargetPicked() == 0) return 0x7d;
        gOv002_Chain.index = gOv002_Duel.selectedIndex;
        return 0x7b;
    case 0x7b:
        Ov002_StartSpecialSummonAskPosition(self->b0,&gOv002_Duel.players[self->b0 & 1].hand[gOv002_Chain.index],1,self->f0 << 16);
        return 0x7a;
    case 0x7a:
        if (Ov002_CountSlotsWhere(self, fit_func_ov002_021e961c) == 0) return 0;
        if (gOv002_PlayerTypes[self->b0] == 1) gOv002_Duel.dialogResult = 1;
        else Ov002_AskYesNo(0x68);
        return 0x79;
    case 0x79:
        if (gOv002_Duel.dialogResult == 0) return 0;
        Ov002_StartKind10SlotSelection(self->b0, self->f0, fit_func_ov002_021e961c);
        return 0x78;
    case 0x78:
        if (Ov002_IsTargetPicked() == 0) return 0x7a;
        Ov002_DestroySlot(self,gOv002_Duel.selectedPlayer,
                          gOv002_Duel.selectedArea + gOv002_Duel.selectedIndex);
        return 0;
    default: return 0;
    }
}

#include "adapter.h"

GX_TRIGGER(Ov002_ResolveMagicalDimension)
