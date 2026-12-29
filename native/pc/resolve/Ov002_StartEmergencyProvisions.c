#include "game/ov002_duel.h"

typedef struct {
 unsigned short id;
 unsigned short side:1;
 unsigned short index:5;
 unsigned short rest:10;
 unsigned int pad;
 unsigned short masks[2];
 unsigned short count;
} Self;
typedef struct { char pad[0x5b4]; int state; } State;
extern State gOv002_Chain;

extern int gOv002_PlayerTypes[];
extern void Ov002_ShowPrompt(int a, int b);
extern void Ov002_SendSlotsWithoutSourceId(unsigned short *p, int arg1);
extern int Ov002_EffectFitsUnmarkedSlot(void *arg0, int arg1, int arg2);
extern int Ov002_EffectFitsSlot(void *a0, int a1, int a2);
extern int Ov002_CountSlotsWhere(void *self, int (*fn)());
extern void Ov002_StartSlotSelection(int arg0, int arg1,
				     int (*arg2)(void *, int, int));
extern int Ov002_IsTargetPicked(void);
extern void Ov002_RecordSelectedAction(int bit0, int val5, int val8, int flag);
int Ov002_StartEmergencyProvisions(Self *self, Self *other) {
 int row, index, extra;
 switch (gOv002_Chain.state) {
 case 0:
  self->masks[1]=0;
  self->masks[0]=0;
  self->count=0;
  Ov002_ShowPrompt(self->side,0x3a);
  gOv002_Chain.state++;
  /* fall through */
 case 1:
  if (gOv002_PlayerTypes[self->side] == 1 && self->side == other->side && Ov002_EffectFitsSlot(self,other->side,other->index)) {
   gOv002_Duel.selectionPlayer=self->side;
   Ov002_RecordSelectedAction(other->side,other->index,0,0xb);
   gOv002_Chain.state++;
   return 0;
  }
  Ov002_StartSlotSelection(self->side,self->id,Ov002_EffectFitsUnmarkedSlot);
  gOv002_Chain.state++;
  return 0;
 case 2:
  if (Ov002_IsTargetPicked()) {
   row=gOv002_Duel.selectedPlayer;
   index=gOv002_Duel.selectedArea;
   extra=gOv002_Duel.selectedIndex;
   self->count++;
   index += extra;
   self->masks[row] |= 1 << index;
   if (gOv002_PlayerTypes[self->side] == 1) {
    gOv002_Chain.state++;
    return 0;
   }
   if (Ov002_CountSlotsWhere(self,Ov002_EffectFitsUnmarkedSlot) == 0) {
    gOv002_Chain.state++;
    return 0;
   }
   gOv002_Chain.state--;
   return 0;
  }
  if (self->count == 0) {
   gOv002_Chain.state=0;
   return 0;
  }
  gOv002_Chain.state++;
  return 0;
 case 3:
  Ov002_SendSlotsWithoutSourceId((unsigned short *)self,self->masks[0]|(self->masks[1]<<16));
  self->masks[0]=self->count;
  gOv002_Chain.state++;
  return 0;
 }
 return 1;
}

#include "adapter.h"
GX_RECORDS(Ov002_StartEmergencyProvisions, 0)
