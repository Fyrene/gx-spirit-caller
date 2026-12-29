#include "game/ov002_duel.h"

typedef struct { u16 id; u16 side:1; u16 rest:15; u16 pad:2; u16 flag:1; u16 more:13; u16 unk; u16 count[4]; } Obj;
typedef struct { char pad[0x5a8]; int state, side, flags; } Global;
extern Global gOv002_Chain;

extern Ov002CardWord gOv002_CardListCards[];
extern unsigned int Card_GetLevel(int id);
extern int Card_IsMonster(int x);
extern int Card_IsFusion(int unused0);
extern int Card_IsToken(int unused0);
extern int Card_IsSpecialSummonOnly(int a);
extern int Ov002_CountFreeMonsterZones(int arg0);
extern int Ov002_FindFreeMonsterZone(int arg0);
extern int Ov002_IsCardVisible(int player,int kind,int extra);
extern int Ov002_LacksPlayerEffect1A1B(int arg);
extern int Ov002_CanSpecialSummon(int a);
extern int Ov002_CanSpecialSummonCard(int arg0,int arg1);
extern void Ov002_QueueShowTargetAtDeckTop(int arg0);
extern void Ov002_QueueShuffleMonsterSlots(unsigned player,unsigned mask);
extern int Ov002_ReturnSlotsToDeck(void *a,int b);
extern void Ov002_QueueSendCardId(int arg0,int arg1);
extern void Ov002_SendDeckTopToGrave(int a, int b, int c);
extern void Ov002_QueueFlipDeckTopDisplay(int player);
extern void Ov002_QueueDeckShuffle(int arg0);
extern void Ov002_BeginEventGroup(void);
extern void Ov002_EndEventGroup(void);
extern void Ov002_StartSpecialSummon(int a,Ov002CardWord *b,int c,int d,u32 e);
int Ov002_ResolveMorphingJar2(Obj *self) {
 int i,j,side,id;
 if (self->flag) return 0;
 switch (gOv002_Chain.state) {
 case 0x80:
  self->count[0]=0; self->count[1]=0;
  for(i=0;i<2;i++) {
   for(j=0;j<5;j++) {
    Ov002CardWord *p = &gOv002_Duel.players[i&1].slots[j].card;
    id=p->id;
    if(Card_IsMonster(id)!=0 && Card_IsToken(id)==0 && Card_IsFusion(id)==0) self->count[p->player]++;
   }
  }
  Ov002_ReturnSlotsToDeck(self,0x1f001f);
  for(i=0;i<2;i++) {
   side=gOv002_Duel.turnPlayer^i;
   if(self->count[side]!=0) Ov002_QueueDeckShuffle(side);
  }
  return 0x7f;
 case 0x7f:
  gOv002_Chain.side=gOv002_Duel.turnPlayer;
  self->count[2]=0; self->count[3]=0;
  i=Ov002_CanSpecialSummon(0);
  gOv002_Chain.flags=i|(Ov002_CanSpecialSummon(1)<<1);
  Ov002_BeginEventGroup();
  return 0x7e;
 case 0x7e: {
  Ov002Player *row;
  if(gOv002_Duel.players[gOv002_Chain.side&1].deckCount!=0 && self->count[gOv002_Chain.side]!=0) {
   row=&gOv002_Duel.players[gOv002_Chain.side&1];
   i=row->deck[0].player;
   id=row->deck[0].id;
   side=gOv002_Chain.side;
   Ov002_QueueSendCardId(side,id);
   if(Ov002_IsCardVisible(side,13,0)==0) Ov002_QueueFlipDeckTopDisplay(side);
   Ov002_QueueShowTargetAtDeckTop(side);
   if(Card_IsMonster(id)!=0) {
    self->count[side]--;
    if((int)Card_GetLevel(id)<5 && Ov002_CanSpecialSummonCard(side,id)!=0 && Ov002_LacksPlayerEffect1A1B(side)!=0 && Ov002_CountFreeMonsterZones(i)>0 && ((gOv002_Chain.flags>>i)&1)) {
     Ov002_CopyCardWord(gOv002_CardListCards,row->deck);
     return 0x7d;
    }
   }
   return 0x7c;
  }
  return 0x7b;
 }
 case 0x7d: {
  Ov002CardWord *p=(Ov002CardWord *)gOv002_CardListCards;
  i=p->player;
  id=p->id;
  Ov002_StartSpecialSummon(i,p,Card_IsSpecialSummonOnly(id),1,0);
  self->count[i+2]|=1<<Ov002_FindFreeMonsterZone(i);
  return 0x7b;
 }
 case 0x7c:
  side=gOv002_Chain.side;
  Ov002_SendDeckTopToGrave(side,1,side!=self->side);
        /* fall through */
 case 0x7b:
  side=gOv002_Chain.side;
  if(self->count[side]!=0) return 0x7e;
  gOv002_Chain.side=1-side;
  return gOv002_Chain.side!=gOv002_Duel.turnPlayer?0x7e:0x78;
 case 0x78:
  for(i=0;i<2;i++) {
   side=gOv002_Duel.turnPlayer^i;
   Ov002_QueueShuffleMonsterSlots(side,self->count[side+2]);
  }
  Ov002_EndEventGroup();
  return 0;
 }
 return 0;
}

#include "adapter.h"

GX_TRIGGER(Ov002_ResolveMorphingJar2)
