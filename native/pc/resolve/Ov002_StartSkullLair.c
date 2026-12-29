#include "game/ov002_duel.h"

typedef struct { u16 id; u16 side:1; u16 pad:11; u16 mode:2; u16 pad2:2; u16 f4,f6,count,limit; } Self;
struct Ov002Self { u16 f0; u16 b0:1; };
typedef Self Self02203b8c;
struct State { char pad[0x5b4]; int step; int f5b8; int index; };
extern struct State gOv002_Chain;

extern int gOv002_PlayerTypes[];

extern void Ov002_ShowPrompt(int a,int b);
extern int Ov002_AskYesNo(int x);
extern void Ov002_OpenCardList(int player,int phase,int card,int arg);
extern int *Ov002_GetChosenListCard(void);
extern void Ov002_SelectListCardByOrder(s32 id);
extern int Ov002_SlotHasEffect(int arg0,int arg1,int arg2);
extern int Ov002_CountMonsters(int arg0);
extern int Ov002_CountMonstersInGrave(int self);
extern int Ov002_GetSlotLevel(int player, int slot);
extern void Ov002_QueueRemoveFromPlayByGraveCopy(int arg0,void *arg1,int arg2);
extern int Ov002_RemoveSlotFromPlay(void *a,int b,int c,int flags);
extern int Ov002_IsOwnOccupiedMonsterSlot(void *self,int player,int idx);
extern int Ov002_CanActivateRemoveMonstersByLevel(Self02203b8c *self, int arg1);
extern int Ov002_CountFittingSlots(void *self);
extern int Ov002_CountFittingSlotsOf(void *a,int b);
#include "links/slot_selection.h"
extern int Ov002_IsTargetPicked(void);
extern int Ov002_AiChooseListCards(int arg0,int arg1,int arg2,int limit);
int Ov002_StartSkullLair(Self *self, int arg1) {
    int limit, n;
    int low,high;
    int p,s,found;
    u32 id;
    switch (gOv002_Chain.step) {
    case 0:
        if (self->mode==3) {
            gOv002_Duel.dialogResult=1;
        } else if (Ov002_CanActivateRemoveMonstersByLevel(self, arg1)==2) {
            if (gOv002_PlayerTypes[self->side]==1) gOv002_Duel.dialogResult=1;
            else Ov002_AskYesNo(0x10e);
        } else gOv002_Duel.dialogResult=0;
        gOv002_Chain.step++;
        return 0;
    case 1:
        self->count=gOv002_Duel.dialogResult;
        if (gOv002_Duel.dialogResult==0) return 1;
        gOv002_Chain.step++;
        return 0;
    }
    if (Ov002_SlotHasEffect(self->side,11,0x14a0)==0) {
        switch(gOv002_Chain.step) {
        case 2:
            if(gOv002_PlayerTypes[self->side]==1) {
                if(Ov002_CountMonstersInGrave(self->side)>12) n=12;
                else n=Ov002_CountMonstersInGrave(self->side);
                for(limit=n;limit>0;limit--) {
                    self->limit=limit;
                    if(Ov002_CountFittingSlotsOf(self,1-self->side)!=0) break;
                }
                if(limit==0) {
                    for(limit=1;limit<=n;limit++) {
                        self->limit=limit;
                        if(Ov002_CountFittingSlotsOf(self,self->side)!=0) break;
                    }
                }
                Ov002_AiChooseListCards(self->side,self->id,0,limit);
                gOv002_Chain.step=5;
                gOv002_Chain.index=0;
                return 0;
            }
            Ov002_ShowPrompt(self->side,0xa4);
            gOv002_Chain.step++;
            return 0;
        case 3:
            Ov002_OpenCardList(self->side,0x33,self->id,0);
            gOv002_Chain.step++;
            return 0;
        case 4:
            self->limit=gOv002_Duel.dialogResult;
            if(Ov002_CountFittingSlots(self)==0) {
                gOv002_Chain.step--;
                return 0;
            }
            gOv002_Chain.step++;
            gOv002_Chain.index=0;
            return 0;
        case 5:
            if(gOv002_Chain.index<gOv002_Duel.dialogResult) {
                Ov002_SelectListCardByOrder(gOv002_Chain.index+1);
                Ov002_QueueRemoveFromPlayByGraveCopy(self->side,Ov002_GetChosenListCard(),0);
                gOv002_Chain.index++;
                return 0;
            }
            break;
        }
    } else {
        switch(gOv002_Chain.step) {
        case 2:
            Ov002_ShowPrompt(self->side,0xa4);
            gOv002_Chain.step++;
            gOv002_Chain.index=0;
            return 0;
        case 3:
            if(Ov002_CountMonsters(self->side)==0) {
                gOv002_Chain.step=5;
                return 0;
            }
            low=gOv002_Chain.index;
            high=low+Ov002_CountMonsters(self->side);
            found=0;
            for(p=0;p<2;p++) {
                Ov002Slot *slot = gOv002_Duel.players[p & 1].slots;
                for(s=0;s<5;s++,slot++) {
                    id=slot->card.id;
                    int value=Ov002_GetSlotLevel(p,s);
                    if(id!=0 && value>low && value<=high) {
                        found=1;
                        break;
                    }
                }
            }
            if(found==0) {
                gOv002_Chain.step=5;
                return 0;
            }
            Ov002_StartSlotSelection(self->side,self->id,Ov002_IsOwnOccupiedMonsterSlot);
            gOv002_Chain.step++;
            return 0;
        case 4:
            if(Ov002_IsTargetPicked()!=0) {
                Ov002_RemoveSlotFromPlay(self,gOv002_Duel.selectedPlayer,gOv002_Duel.selectedArea+gOv002_Duel.selectedIndex,0);
                gOv002_Chain.index++;
                gOv002_Chain.step--;
            } else {
                if(gOv002_Chain.index==0) gOv002_Chain.step=0;
                else {
                    self->limit=gOv002_Chain.index;
                    if(Ov002_CountFittingSlots(self)!=0) gOv002_Chain.step++;
                }
            }
            return 0;
        case 5:
            self->limit=gOv002_Chain.index;
            gOv002_Chain.step++;
            return 0;
        }
    }
    return 1;
}

#include "adapter.h"
GX_CONTEXT_FLAG(Ov002_StartSkullLair)
