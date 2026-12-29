#include "game/ov002_duel.h"

struct Self { u16 id; u16 side:1; u16 slot:5; u16 rest:10; u16 pad4:6; u16 field:9; u16 rest4:1; };
struct State { char pad[0x5b8]; int step; };
extern struct State gOv002_Chain;

extern int gOv002_PlayerTypes[];
extern int Ov002_CountFittingSlots(void *self);
extern void Ov002_AddTarget(struct Self *self,int side,int slot);
extern int Ov002_EffectFitsSlot(void *a0,int a1,int a2);
extern int Ov002_AiFindStrongestMonster(int side,int other,int previous,int a,int b);
extern int Ov002_AskYesNo(int x);
extern void Ov002_StartSlotSelection(int arg0,int arg1,
				     int (*arg2)(void *, int, int));
extern int Ov002_IsTargetPicked(void);
extern int Ov002_FitsUnchosenSlot(void *arg0,int arg1,int arg2);
int Ov002_ChoosePenguinSoldier(struct Self *self) {
    switch(gOv002_Chain.step) {
    case 0:
        if(Ov002_CountFittingSlots(self)==0) return 1;
        if(gOv002_PlayerTypes[self->side]==1) {
            int count=0;
            int previous=-1;
            if(gOv002_Duel.players[self->side & 1].slots[self->slot].card.index * 2 + gOv002_Duel.players[self->side & 1].slots[self->slot].card.player == self->field) {
                Ov002_AddTarget(self,self->side,self->slot);
                count++;
            }
            for(;count<2;count++) {
                previous=Ov002_AiFindStrongestMonster(self->side,1-self->side,previous,1,1);
                if(previous>-1 && Ov002_EffectFitsSlot(self,1-self->side,previous)!=0)
                    Ov002_AddTarget(self,1-self->side,previous);
            }
            return 1;
        }
        Ov002_AskYesNo(0x73);
        gOv002_Chain.step++;
        return 0;
    case 1:
        if(gOv002_Duel.dialogResult==0) return 1;
        Ov002_StartSlotSelection(self->side,self->id,Ov002_FitsUnchosenSlot);
        gOv002_Chain.step++;
        return 0;
    case 2:
        if(Ov002_IsTargetPicked()) {
            Ov002_AddTarget(self,gOv002_Duel.selectedPlayer,gOv002_Duel.selectedArea+gOv002_Duel.selectedIndex);
            if(Ov002_CountFittingSlots(self)==1) return 1;
            gOv002_Chain.step++;
            return 0;
        }
        gOv002_Chain.step-=2;
        return 0;
    case 3:
        Ov002_AskYesNo(0x75);
        gOv002_Chain.step++;
        return 0;
    case 4:
        if(gOv002_Duel.dialogResult==0) return 1;
        Ov002_StartSlotSelection(self->side,self->id,Ov002_FitsUnchosenSlot);
        gOv002_Chain.step++;
        return 0;
    case 5:
        if(Ov002_IsTargetPicked()) {
            Ov002_AddTarget(self,gOv002_Duel.selectedPlayer,gOv002_Duel.selectedArea+gOv002_Duel.selectedIndex);
            return 1;
        }
        gOv002_Chain.step-=2;
        return 0;
    }
    return 0;
}

#include "adapter.h"
GX_TRIGGER(Ov002_ChoosePenguinSoldier)
