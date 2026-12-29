typedef unsigned short u16;
typedef unsigned int u32;
#include "resolve/adapter.h"
struct Bits { u16 player:1; u16 index:5; u16 rest:10; };
struct Self { u16 id; struct Bits bits; u16 pad4:6; u16 field4:9; u16 top4:1; u16 p6,p8,pa,choice,result; };
struct Func022059d8Self;
struct F021f4a4c_Self;
struct Func021f49d0Self;
typedef struct { char _pad[6]; unsigned short field6:8; unsigned short pad6h:8; } S021b8ecc;
struct Control { char pad[0x5b4]; int state; };
extern struct Control gOv002_Chain;
struct Entry { u32 id:13; u32 flag:1; u32 pad:8; u32 index:8; u32 rest:2; char unused[16]; };
struct Player { char pad[0x30]; struct Entry slots[100]; char tail[104]; };
extern char data_ov002_022d016c[], gOv002_Duel_DeckCount[], gOv002_HandCounts[];
extern struct Player gOv002_Duel[];
extern int gOv002_PlayerTypes[];
extern int Ov002_CountFittingSlots(void *);
extern int Ov002_CountTributableMonstersExcept(int,int);
extern int Ov002_CanActivateUnionEquipOrSummon(struct Func022059d8Self *,int);
extern int Ov002_CountActiveCards(int);
extern int Ov002_SlotHasEffect(int,int,int);
extern int Ov002_TargetsOneMonsterSlot(S021b8ecc *);
extern int Ov002_HasSendableHandCost(int,int,int,int,int);
extern int Ov002_FindFreeSpellZone(int);
extern int Ov002_CanSpecialSummon(int);
extern int Ov002_CountFreeMonsterZones(int);
extern int Ov002_CountInGrave(int,int);
extern int Ov002_CountActiveCardsOf(int,int,int);
extern int Ov002_CountFittingSlotsOf(void *,int);
extern int Ov002_GetEffectOptionMessage(int,int);
extern int Ov002_AskFromFourOptions(int,int,int,int,int,u32);
extern void Ov002_RequestShowSelection(int,int,int);
extern void Ov002_RequestTributeChoice(int arg0, unsigned short arg1, int arg2);
extern int Ov002_StartPayLifePoints(struct Func021f49d0Self *);
extern int Ov002_StartMarkOncePerTurn(struct F021f4a4c_Self *,int);
extern int Ov002_GetEquippedSlot(int,int);
extern void Ov002_TributeOwnSlot(int,int);
extern void Ov002_QueueAddSlotEffect(int arg0, int arg1, unsigned short arg2, int arg3, unsigned short arg4);
extern void Ov002_RequestSendHandAsCost(int,int,int,int);
#define STATE (gOv002_Chain.state)
#define MODE (*(int *)(data_ov002_022d016c+0xcf8))
#define SELECT (*(int *)(data_ov002_022d016c+0xd44))
#define COUNT(p) (*(u32 *)(gOv002_Duel_DeckCount+((p)&1)*0x868))
int Ov002_StartChooseEffectAndPayCost(struct Self *self,S021b8ecc *arg1) {
 int message=0x103;
 int flags=0;
 switch (STATE) {
 case 0:
  switch (self->id) {
  case 0x1298:
   self->choice=2; flags=1;
   if(Ov002_CountFittingSlots(self)) flags|=2;
   break;
  case 0x14e0:
   flags=1;
   if(Ov002_CountFittingSlots(self)) flags|=2;
   break;
  case 0x1581:
   self->choice=2; flags=1;
   if(Ov002_CountFittingSlots(self)) {
    if(Ov002_CountTributableMonstersExcept(self->bits.player,-1)) flags|=2;
   }
   break;
  case 0x1599:
   if(COUNT(self->bits.player)) flags|=1;
   if(COUNT(1-self->bits.player)) flags|=2;
   message=0x117;
   break;
  case 0x15cf:
   if(Ov002_CanActivateUnionEquipOrSummon((struct Func022059d8Self *)self,arg1 != 0)) flags|=1;
   if(MODE==2) { if(Ov002_CountActiveCards(0x13f2)==0) flags|=2; }
   break;
  case 0x15d3: case 0x1916:
   if(Ov002_CanActivateUnionEquipOrSummon((struct Func022059d8Self *)self,arg1 != 0)) flags|=1;
   if(Ov002_SlotHasEffect(self->bits.player,self->bits.index,0x15d3)==0) flags|=2;
   break;
  case 0x15e7: case 0x1885: flags=3; break;
  case 0x15f1:
   if (!arg1) pc_missing_link(__func__);
   if(Ov002_TargetsOneMonsterSlot(arg1)) flags|=1;
   if(Ov002_HasSendableHandCost(self->bits.player,1,self->field4,0,1)) flags|=2;
   break;
  case 0x15f7:
   self->choice=1;
   if(Ov002_FindFreeSpellZone(self->bits.player)>=0) {
    if(Ov002_CountFittingSlots(self)) flags|=1;
   }
   self->choice=2;
   if(Ov002_CanSpecialSummon(self->bits.player)) {
    if(Ov002_CountFreeMonsterZones(self->bits.player)) {
     if(Ov002_CountFittingSlots(self)) flags|=2;
    }
   }
   break;
  case 0x1679:
   if(Ov002_CountInGrave(self->bits.player,0x167a)) flags|=1;
   if(Ov002_CountInGrave(self->bits.player,0x167b)) flags|=2;
   break;
  case 0x1776:
   flags=1;
   if(Ov002_CountFittingSlots(self)) { if(COUNT(self->bits.player)>=2) flags|=2; }
   break;
  case 0x1841: {
   int player=self->bits.player;
   if(COUNT(player)) {
    if(MODE==0 || Ov002_CountActiveCardsOf(1-player,0x178b,-1)==0) flags|=1;
   }
   if(*(u32 *)(gOv002_HandCounts+((1-self->bits.player)&1)*0x868)) flags|=2;
   break;
  }
  }
  if(flags==0) return -1;
  if(gOv002_PlayerTypes[self->bits.player]==1) {
   switch(self->id) {
   case 0x1298:
    if(Ov002_CountFittingSlotsOf(self,1-self->bits.player)) SELECT=1;
    else SELECT=0;
    break;
   case 0x14e0:
    if((flags&2) && Ov002_CountFittingSlotsOf(self,1-self->bits.player)) SELECT=1;
    else SELECT=0;
    break;
   case 0x1599: case 0x1679: case 0x1776:
    if(flags&2) SELECT=1;
    else SELECT=0;
    break;
   default:
    if(flags&1) SELECT=0;
    else SELECT=1;
    break;
   }
  } else {
   int first=Ov002_GetEffectOptionMessage(self->id,0);
   int second=Ov002_GetEffectOptionMessage(self->id,1);
   Ov002_AskFromFourOptions(message,first,second,0,0,flags);
  }
  STATE++;
  return 0;
 case 1:
  self->choice=SELECT+1;
  Ov002_RequestShowSelection(1-self->bits.player,self->id,SELECT);
  STATE++;
  return flags;
 case 2:
  switch(self->id) {
  case 0x1581:
   if(self->choice==2) Ov002_RequestTributeChoice(self->bits.player,0xffff,1);
   break;
  case 0x1599:
   Ov002_StartPayLifePoints((struct Func021f49d0Self *)self);
   Ov002_StartMarkOncePerTurn((struct F021f4a4c_Self *)self,arg1 != 0);
   break;
  case 0x15cf:
   if(self->choice==1) Ov002_StartMarkOncePerTurn((struct F021f4a4c_Self *)self,arg1 != 0);
   if(self->choice==2) {
    int key=Ov002_GetEquippedSlot(self->bits.player,self->bits.index);
    struct Entry *entry;
    Ov002_TributeOwnSlot(self->bits.player,self->bits.index);
    entry=&gOv002_Duel[(unsigned char)key&1].slots[(short)(unsigned char)((u16)key>>8)];
    self->result=entry->index*2+entry->flag;
   }
   break;
  case 0x15d3: case 0x1916:
   if(self->choice==1) Ov002_StartMarkOncePerTurn((struct F021f4a4c_Self *)self,arg1 != 0);
   if(self->choice==2) Ov002_QueueAddSlotEffect(self->bits.player,self->bits.index,0x15d3,2,0);
   break;
  case 0x15f1:
   if(self->choice==2) Ov002_RequestSendHandAsCost(self->bits.player,1,0,1);
   break;
  case 0x1679:
   Ov002_StartPayLifePoints((struct Func021f49d0Self *)self);
   break;
  }
  return 1;
 }
 return flags;
}

#include "adapter.h"
GX_RECORDS(Ov002_StartChooseEffectAndPayCost, 0)
