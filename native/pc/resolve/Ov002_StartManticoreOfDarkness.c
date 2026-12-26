typedef unsigned short u16;
typedef unsigned int u32;
struct Obj { u16 id; u16 side:1; u16 field:5; u16 rest:10; u16 low:6; u16 index:9; u16 top:1; };
struct State { char pad[0x5b4]; int step; };
#include "request/request.h"
extern struct State data_ov002_022ce288;
extern int data_ov002_022cd744[];
extern void func_ov002_021ae400(int a,int b);
extern int func_ov002_021ae4bc(int self,int idx);
extern int Ov002_CountFaceUpCardsOf(int player, int id);
extern void Ov002_QueueCardActivation(int arg0,int arg1,int idx);
extern int func_ov002_021f8a14(int a,int b,int c);
extern void func_ov002_022592ec(int arg0);
extern int Ov002_IsTargetPicked(void);
extern int Ov002_SendSlotWithoutSourceId(void *arg0,int arg1,int arg2);
int Ov002_StartManticoreOfDarkness(struct Obj *self) {
    switch(data_ov002_022ce288.step) {
    case 0:
        if(data_ov002_022cd744[self->side] == 1) {
            if(Ov002_CountFaceUpCardsOf(self->side,self->id) != 0)
                data_ov002_022cf16c.dialogResult=0;
            else
                data_ov002_022cf16c.dialogResult=1;
        } else {
            func_ov002_021ae4bc(250,self->index);
        }
        data_ov002_022ce288.step++;
        return 0;
    case 1:
        if(data_ov002_022cf16c.dialogResult == 0) return -1;
        Ov002_QueueCardActivation(self->side,self->field,self->index);
        data_ov002_022ce288.step++;
        return 0;
    case 2:
        func_ov002_021ae400(self->side,0x3a);
        if(data_ov002_022cd744[self->side] == 1)
            Ov002_AiPickTarget(self->side,self->id,func_ov002_021f8a14);
        else
            func_ov002_022592ec(pc_request_reference(func_ov002_021f8a14));
        data_ov002_022ce288.step++;
        return 0;
    case 3:
        if(Ov002_IsTargetPicked() != 0) {
            int side = data_ov002_022cf16c.selectedPlayer;
            int index = data_ov002_022cf16c.selectedIndex;
            if(data_ov002_022cf16c.selectedArea == 11) {
                Ov002_SendHandCardToGrave(side,&data_ov002_022cf16c.players[side & 1].hand[index],0);
            } else {
                Ov002_SendSlotWithoutSourceId(self,side,data_ov002_022cf16c.selectedArea+index);
            }
            return 1;
        }
        data_ov002_022ce288.step--;
        return 0;
    default: return 1;
    }
}


#include "adapter.h"
GX_TRIGGER(Ov002_StartManticoreOfDarkness)
