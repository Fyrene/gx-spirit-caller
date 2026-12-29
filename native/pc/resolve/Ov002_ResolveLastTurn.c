#include "game/ov002_duel.h"

struct Self { unsigned short value; unsigned short side:1; unsigned short pad:11; unsigned short mode:2; unsigned short rest:2; };
struct State { char pad[0x5a8]; int state; int choice; };
extern struct State gOv002_Chain;

extern void Ov002_ShowPrompt(int a, int b);
extern void Ov002_QueueAddSlotEffect(int arg0, int arg1, unsigned short arg2, int arg3, unsigned short arg4);
extern void Ov002_SendHandCardToGrave(int, void *, int);
extern int Ov002_SendSlotsToGrave(void *a,int b);
extern void Ov002_AddPlayerEffect(int a,int b,int c,int d);
extern int Ov002_EffectStillFitsSlot(void *, int, int);
extern int Ov002_CountFittingSlots(void *self);
#include "links/slot_selection.h"
extern int Ov002_IsTargetPicked(void);
int Ov002_ResolveLastTurn(struct Self *self) {
    if(self->mode==0) {
        switch(gOv002_Chain.state) {
        case 0x80:
            if(gOv002_Duel.flags & 1) return 0;
            gOv002_Chain.choice=0x10;
            if(Ov002_CountFittingSlots(self)==0) return 0x7d;
            Ov002_ShowPrompt(self->side,0x7c);
            Ov002_StartSlotSelection(self->side, self->value, Ov002_EffectStillFitsSlot);
            return 0x7f;
        case 0x7f:
            if(Ov002_IsTargetPicked()==0) return 0x80;
            gOv002_Chain.choice=gOv002_Duel.selectedArea+gOv002_Duel.selectedIndex;
            return 0x7e;
        case 0x7e:
            if(gOv002_Chain.choice<=4)
                Ov002_QueueAddSlotEffect(self->side,gOv002_Chain.choice,self->value,1,0);
            return 0x7d;
        case 0x7d: {
            int mask=-1;
            if(gOv002_Chain.choice!=0x10)
                mask &= ~(1 << (gOv002_Chain.choice + (self->side << 4)));
            Ov002_SendSlotsToGrave(self,mask);
            return 0x7c;
        }
        case 0x7c: {
            int i;
            for(i=0;i<2;i++) {
                int side=gOv002_Duel.turnPlayer ^ i;
                Ov002Player *row = &gOv002_Duel.players[side & 1];
                if(row->handCount!=0) {
                    Ov002_SendHandCardToGrave(side, &row->hand[0], 0);
                    return 0x7c;
                }
            }
            return 0x7b;
        }
        case 0x7b:
            Ov002_AddPlayerEffect((1-self->side),self->value,1,0);
            return 0;
        }
    }
    return 0;
}

#include "adapter.h"

GX_TRIGGER(Ov002_ResolveLastTurn)
