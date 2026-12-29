#include "game/ov002_duel.h"

typedef struct {
 unsigned short id;
 unsigned short side:1;
 unsigned short rest:15;
 unsigned int pad;
 unsigned short masks[2];
 unsigned short count;
} Self;
typedef struct { char pad[0x5b4]; int state; } State;
extern State gOv002_Chain;

extern int Ov002_CountFittingSlots(void *self);
extern void Ov002_ShowPrompt(int a, int b);
extern void Ov002_StartSlotSelection(int arg0, int arg1,
				     int (*arg2)(void *, int, int));
extern int Ov002_IsTargetPicked(void);
extern int Ov002_EffectFitsUnmarkedSlot(void *arg0, int arg1, int arg2);
extern int Ov002_StartScreenCommand(int a, int b, int c, int d);
extern int Ov002_TributeOwnSlots(int arg0, int arg1);
int Ov002_StartDeSpellGermWeapon(Self *self) {
 int side;
 int row;
 int count;
 unsigned int limit;
 Ov002Slot *entry;
 count = Ov002_CountFittingSlots(self);
 limit = gOv002_Duel.players[(1-self->side)&1].deckCount;
 if ((unsigned int)count >= limit) count = limit;
 switch (gOv002_Chain.state) {
 case 0:
  self->masks[1]=0;
  self->masks[0]=0;
  self->count=0;
  if (count == 0) return 0;
  Ov002_ShowPrompt(self->side,0x74);
  gOv002_Chain.state++;
  return 0;
 case 1:
  Ov002_StartSlotSelection(self->side,self->id,Ov002_EffectFitsUnmarkedSlot);
  gOv002_Chain.state++;
  return 0;
 case 2:
  if (Ov002_IsTargetPicked()) {
   side=gOv002_Duel.selectedPlayer;
   row=gOv002_Duel.selectedArea;
   row+=gOv002_Duel.selectedIndex;
   entry=gOv002_Duel.players[side&1].slots;
   Ov002_StartScreenCommand(0x28,side,row,entry[row].card.index*2+entry[row].card.player);
   self->masks[side]|=1<<row;
   self->count++;
   if (self->count >= count) gOv002_Chain.state++;
   else gOv002_Chain.state--;
   return 0;
  }
  if (self->count == 0) {
   Ov002_StartScreenCommand(0x29,0,0,0);
   gOv002_Chain.state=0;
   return 0;
  }
  gOv002_Chain.state++;
  return 0;
 case 3:
  Ov002_TributeOwnSlots(self->side,self->masks[0]|(self->masks[1]<<16));
  return 1;
 }
 return 0;
}

#include "adapter.h"
GX_TRIGGER(Ov002_StartDeSpellGermWeapon)
