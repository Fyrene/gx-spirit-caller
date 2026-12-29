#include "game/ov002_duel.h"

struct Flags { u16 bit0:1; u16 rest:15; };
struct Self { u16 id; struct Flags flags; u16 pad[2]; u16 count; };
struct F021f4a4c_F2 { u16 bit0:1; u16 fld5:5; u16 rest:10; };
struct F021f4a4c_Self { u16 pad0; struct F021f4a4c_F2 f2; };
struct Ov002Self { u16 f0; u16 b0:1; };
struct State { char pad[0x5b4]; int step; };
extern struct State gOv002_Chain;

extern int Ov002_SlotHasEffect(int arg0,int arg1,int arg2);
extern int Ov002_StartMarkOncePerTurn(struct F021f4a4c_Self *self,int unused1);
extern int Ov002_CanRemoveFromGrave(int arg0,int arg1);
extern int Ov002_CountListableCards(int side,int arg1,int arg2);
extern void Ov002_QueueShowCardEffect(int arg0,int arg1);
extern void Ov002_ShowPrompt(int a,int b);
extern int Ov002_CountMonsters(int arg0);
#include "links/slot_selection.h"
extern PcFit Ov002_IsOwnOccupiedMonsterSlot;
extern int Ov002_IsTargetPicked(void);
extern int Ov002_RemoveSlotFromPlay(void *a,int b,int c,int flags);
extern void Ov002_OpenCardList(int player,int phase,int card,int arg);
extern u32 *Ov002_GetListCardByOrder(int id);
extern void Ov002_QueueRemoveFromPlayByGraveCopy(int arg0,void *arg1,int arg2);
int Ov002_StartRemoveFromFieldOrGrave(struct Self *self,int arg1) {
    int found;
    int i;
    found=Ov002_SlotHasEffect(self->flags.bit0,11,0x14a0);
    if (gOv002_Chain.step==0) {
        Ov002_StartMarkOncePerTurn((struct F021f4a4c_Self *)self,arg1);
        self->count=0;
        if (!Ov002_CanRemoveFromGrave(self->flags.bit0,self->flags.bit0)) return -1;
        if (!found) {
            if (!Ov002_CountListableCards(self->flags.bit0,self->id,0)) return -1;
        }
    }
    if (found) {
        switch(gOv002_Chain.step) {
        case 0:
            Ov002_QueueShowCardEffect(self->flags.bit0,0x14a0);
            Ov002_ShowPrompt(self->flags.bit0,0x50);
            gOv002_Chain.step++;
            return 0;
        case 1:
            if (!Ov002_CountMonsters(self->flags.bit0)) return 1;
            Ov002_StartSlotSelection(self->flags.bit0,self->id,Ov002_IsOwnOccupiedMonsterSlot);
            gOv002_Chain.step++;
            return 0;
        case 2:
            if (Ov002_IsTargetPicked()) {
                Ov002_RemoveSlotFromPlay(self,gOv002_Duel.selectedPlayer,gOv002_Duel.selectedArea+gOv002_Duel.selectedIndex,0);
                self->count++;
                if (self->count==3) return 1;
                gOv002_Chain.step--;
            } else {
                if (self->count!=0) return 1;
            }
            return 0;
        }
    } else {
        switch(gOv002_Chain.step) {
        case 0:
            Ov002_ShowPrompt(self->flags.bit0,0x56);
            gOv002_Chain.step++;
            return 0;
        case 1:
            Ov002_OpenCardList(self->flags.bit0,0x2a,self->id,0);
            gOv002_Chain.step++;
            return 0;
        case 2:
            for(i=0;i<gOv002_Duel.dialogResult;i++) {
                u32 *p=Ov002_GetListCardByOrder(i+1);
                Ov002_QueueRemoveFromPlayByGraveCopy(self->flags.bit0,p,0);
            }
            self->count=gOv002_Duel.dialogResult;
            gOv002_Chain.step++;
            return 0;
        }
    }
    return 1;
}

#include "adapter.h"
GX_CONTEXT_FLAG(Ov002_StartRemoveFromFieldOrGrave)
