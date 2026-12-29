typedef struct {
 unsigned short id;
 unsigned short side:1;
 unsigned short index:5;
 unsigned short rest:10;
 unsigned short pad6:6;
 unsigned short value:9;
 unsigned short top:1;
 unsigned short pad;
 unsigned short amount;
 unsigned short padA;
 unsigned short choice;
} Self;
typedef struct { char pad[0x5b4]; int state; } State;
typedef struct { char pad[0xcec]; int side; int pad0[2]; unsigned int phase; char pad1[0x48]; int choice; } Command;
extern State gOv002_Chain;
extern Command data_ov002_022d016c;
extern int gOv002_PlayerTypes[];
#include "game/ov002_duel.h"
extern int Ov002_IsTriggerEventMissing(Self *);
extern void Ov002_ShowPrompt(int,int);
extern int Ov002_CountFittingSlots(void *);
extern int Ov002_CountListableCards(int,int,int);
extern int Ov002_CountFaceUpMonstersWhere(int,int (*)(int));
extern int Card_IsElementalOrDestinyHero(int);
extern int Ov002_CountMonsters(int);
extern int Ov002_CountFittingSlotsOf(void *,int);
extern int Ov002_GetEffectOptionMessage(int,int);
extern int Ov002_AskFromFourOptions(int,int,int,int,int,int);
extern void Ov002_RequestShowSelection(int,int,int);
extern void Ov002_QueueCardActivation(int,int,int);
extern void Ov002_QueueLoseLifePointsAsCost(int,int);
int Ov002_StartOfferEffectModesAndActivate(Self *self, int unused1) {
 (void)unused1;
 int flags;
 int text;
 switch (gOv002_Chain.state) {
 case 0:
  if (Ov002_IsTriggerEventMissing(self)) {
   Ov002_ShowPrompt(self->side,0x107);
   return -1;
  }
  flags=4;
  switch (self->id) {
  case 0x1388:
   if (Ov002_CountFittingSlots(self)) {
    if (gOv002_Duel.players[self->side].lifePoints>1000) flags|=1;
   }
   if (gOv002_Duel.players[self->side].lifePoints>1) flags|=2;
   break;
  case 0x1532:
   if (gOv002_Duel.players[1-self->side].handCount) flags|=1;
   if (gOv002_Duel.players[1-self->side].deckCount) flags|=2;
   break;
  case 0x161e:
   if (Ov002_CountFittingSlots(self)) flags|=1;
   if (gOv002_Duel.players[1-self->side].deckCount) flags|=2;
   break;
  case 0x1656:
   if (Ov002_CountFittingSlots(self)) flags|=1;
   if (gOv002_Duel.players[1-self->side].deckCount) flags|=2;
   break;
  case 0x1685:
   if (Ov002_CountFittingSlots(self)) flags|=1;
   if (gOv002_Duel.players[1-self->side].deckCount) flags|=2;
   break;
  case 0x1686:
   if (gOv002_Duel.players[self->side].deckCount) flags|=1;
   if (Ov002_CountListableCards(self->side,self->id,0)) flags|=2;
   break;
  case 0x1a80:
   if (Ov002_CountFaceUpMonstersWhere(self->side,Card_IsElementalOrDestinyHero)>1) {
    if (Ov002_CountFittingSlots(self)) flags|=1;
   }
   if (gOv002_Duel.players[self->side].deckCount) flags|=2;
   break;
  }
  if (gOv002_PlayerTypes[self->side]==1) {
   data_ov002_022d016c.choice=2;
   switch (self->id) {
   case 0x1686:
    if (Ov002_CountListableCards(self->side,self->id,1)) data_ov002_022d016c.choice=0;
    else if (flags&2) data_ov002_022d016c.choice=1;
    break;
   case 0x1532:
    if (flags&1) data_ov002_022d016c.choice=0;
    else if (flags&2) data_ov002_022d016c.choice=1;
    break;
   case 0x1388:
    if ((flags&2) && data_ov002_022d016c.side==self->side && data_ov002_022d016c.phase<=3 && Ov002_CountMonsters(1-self->side)==0) data_ov002_022d016c.choice=1;
    else if ((flags&1) && Ov002_CountFittingSlotsOf(self,1-self->side)) data_ov002_022d016c.choice=0;
    break;
   case 0x161e: case 0x1685:
    if ((flags&1) && Ov002_CountFittingSlotsOf(self,1-self->side)) data_ov002_022d016c.choice=0;
    else if (flags&2) data_ov002_022d016c.choice=1;
    break;
   case 0x1656:
    if (Ov002_CountFittingSlotsOf(self,1-self->side)) data_ov002_022d016c.choice=0;
    break;
   case 0x1a80:
    if ((flags&2) && Ov002_CountListableCards(self->side,self->id,0)) data_ov002_022d016c.choice=1;
    if ((flags&1) && Ov002_CountFittingSlotsOf(self,1-self->side)) data_ov002_022d016c.choice=0;
    break;
   }
  } else {
   text=Ov002_GetEffectOptionMessage(self->id,0);
   Ov002_AskFromFourOptions(0x103,text,Ov002_GetEffectOptionMessage(self->id,1),0x1ac,0,flags);
  }
  gOv002_Chain.state++;
  return 0;
 case 1:
  self->choice=data_ov002_022d016c.choice+1;
  Ov002_RequestShowSelection(1-self->side,self->id,data_ov002_022d016c.choice);
  gOv002_Chain.state++;
  return 0;
 case 2:
  if (self->choice==3) return -1;
  Ov002_QueueCardActivation(self->side,self->index,self->value);
  if (self->id==0x1388) {
   if (self->choice==1) Ov002_QueueLoseLifePointsAsCost(self->side,1000);
   if (self->choice==2) {
    self->amount=gOv002_Duel.players[self->side].lifePoints-1;
    Ov002_QueueLoseLifePointsAsCost(self->side,gOv002_Duel.players[self->side].lifePoints-1);
   }
  }
  return 1;
 }
 return 0;
}


#include "adapter.h"
GX_CONTEXT_FLAG(Ov002_StartOfferEffectModesAndActivate)
