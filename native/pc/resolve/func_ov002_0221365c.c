#include "game/ov002_duel.h"

typedef struct Ov002Self { u16 f0; u16 b0:1; u16 rest:15; } Card021c1e44;
struct State { char pad[0x5a8]; int state; unsigned index; };
extern struct State gOv002_Chain;

extern int gOv002_PlayerTypes[];
extern int Card_GetAttack(int);
extern int Card_GetAttackOrUnknown(int);
extern int Card_IsMonster(int);
extern void Ov002_QueueFlipCardDisplay(int,int,int);
extern unsigned Ov002_DestroySlots(void *, unsigned);
extern void Ov002_AddPlayerEffect(int,int,int,int);
extern void Ov002_QueueSetHandOpen(int,int);
extern void Ov002_QueueWait(int);
extern void Ov002_BeginEventGroup(void);
extern void Ov002_EndEventGroup(void);
#include "fits/fits.h"
extern int Ov002_IsVirusDestructionCandidate(void *, int, int);
extern int pc_request_reference(int (*)(int, int, int));
extern int Ov002_RejectRevealSelection(int, int, int);
extern unsigned Ov002_GetSlotMaskWhere(void *,int (*)(void *,int,int));
extern int Ov002_CountSlotsWhere(void *self, int (*fn)());
extern void Ov002_StartKind7LocalSelection(int);
int Ov002_ResolveVirusDestruction(Card021c1e44 *self) {
 int other = 1-self->b0;
 int i;
 switch(gOv002_Chain.state) {
 case 0x80:
  Ov002_QueueSetHandOpen(other,1);
  for(i=0;i<=10;i++) {
   if(fit_func_ov002_021e8b34(self,other,i)) Ov002_QueueFlipCardDisplay(other,i,1);
  }
  return 0x7f;
 case 0x7f:
  Ov002_BeginEventGroup();
  Ov002_DestroySlots(self,
                     Ov002_GetSlotMaskWhere(self, Ov002_IsVirusDestructionCandidate));
  gOv002_Chain.index=0;
  return 0x7e;
 case 0x7e: {
  if(gOv002_Chain.index < gOv002_Duel.players[other&1].handCount) {
  int id;
  do {
   id=gOv002_Duel.players[other&1].hand[gOv002_Chain.index].id;
   if(Card_IsMonster(id)) {
    int yes=0;
    switch(self->f0) {
    case 0x123b: yes=Card_GetAttack(id)>=1500; break;
    case 0x188c: yes=Card_GetAttackOrUnknown(id)<=1500; break;
    }
    if(yes) {
     Ov002_DestroyHandCard(other,gOv002_Chain.index,&gOv002_Duel.players[other&1].hand[gOv002_Chain.index],1);
     return 0x7e;
    }
   }
   gOv002_Chain.index++;
  } while(gOv002_Chain.index < gOv002_Duel.players[other&1].handCount); }
  return 0x7d;
 }
 case 0x7d: {
  int player;
  Ov002_EndEventGroup();
  player=self->b0;
  Ov002_AddPlayerEffect(1-player,self->f0,(u16)(((u8)((gOv002_Duel.turnPlayer==player)+4)<<4)|1),0);
  return 0x7c;
 }
 case 0x7c:
  if(gOv002_Duel.players[other&1].handCount==0) {
   if(!Ov002_CountSlotsWhere(self,fit_func_ov002_021e8b34)) return 0;
  }
  if(gOv002_PlayerTypes[self->b0]==1) Ov002_QueueWait(30);
  else Ov002_StartKind7LocalSelection(pc_request_reference(Ov002_RejectRevealSelection));
  return 0x7b;
 case 0x7b:
  for(i=0;i<=10;i++) {
   if(fit_func_ov002_021e8b34(self,other,i)) Ov002_QueueFlipCardDisplay(other,i,0);
  }
  Ov002_QueueSetHandOpen(1-self->b0,0);
  return 0;
 }
 return 0;
}

#include "adapter.h"

GX_TRIGGER(Ov002_ResolveVirusDestruction)
