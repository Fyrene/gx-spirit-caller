typedef unsigned short u16;
typedef unsigned int u32;
struct Obj { u16 id; u16 side:1; u16 field:5; u16 rest:10; u16 low:6; u16 index:9; u16 top:1; };
struct State { char pad[0x5b4]; int step; };
#include "request/request.h"
extern struct State gOv002_Chain;
extern int gOv002_PlayerTypes[];
extern void Ov002_ShowPrompt(int a,int b);
extern int Ov002_AskYesNoAboutCard(int self,int idx);
extern int Ov002_CountFaceUpCardsOf(int player, int id);
extern void Ov002_QueueCardActivation(int arg0,int arg1,int idx);
extern int Ov002_FilterManticoreOfDarknessCost(int a,int b,int c);
extern void Ov002_StartKind7LocalSelection(int arg0);
extern int Ov002_IsTargetPicked(void);
extern int Ov002_SendSlotWithoutSourceId(void *arg0,int arg1,int arg2);
int Ov002_StartManticoreOfDarkness(struct Obj *self) {
    switch(gOv002_Chain.step) {
    case 0:
        if(gOv002_PlayerTypes[self->side] == 1) {
            if(Ov002_CountFaceUpCardsOf(self->side,self->id) != 0)
                gOv002_Duel.dialogResult=0;
            else
                gOv002_Duel.dialogResult=1;
        } else {
            Ov002_AskYesNoAboutCard(250,self->index);
        }
        gOv002_Chain.step++;
        return 0;
    case 1:
        if(gOv002_Duel.dialogResult == 0) return -1;
        Ov002_QueueCardActivation(self->side,self->field,self->index);
        gOv002_Chain.step++;
        return 0;
    case 2:
        Ov002_ShowPrompt(self->side,0x3a);
        if(gOv002_PlayerTypes[self->side] == 1)
            Ov002_AiPickTarget(self->side,self->id,Ov002_FilterManticoreOfDarknessCost);
        else
            Ov002_StartKind7LocalSelection(pc_request_reference(Ov002_FilterManticoreOfDarknessCost));
        gOv002_Chain.step++;
        return 0;
    case 3:
        if(Ov002_IsTargetPicked() != 0) {
            int side = gOv002_Duel.selectedPlayer;
            int index = gOv002_Duel.selectedIndex;
            if(gOv002_Duel.selectedArea == 11) {
                Ov002_SendHandCardToGrave(side,&gOv002_Duel.players[side & 1].hand[index],0);
            } else {
                Ov002_SendSlotWithoutSourceId(self,side,gOv002_Duel.selectedArea+index);
            }
            return 1;
        }
        gOv002_Chain.step--;
        return 0;
    default: return 1;
    }
}


#include "adapter.h"
GX_TRIGGER(Ov002_StartManticoreOfDarkness)
