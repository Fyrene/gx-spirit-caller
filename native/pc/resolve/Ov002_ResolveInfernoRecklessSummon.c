typedef unsigned short u16;
typedef unsigned char u8;
typedef unsigned int u32;
struct Self { u16 id; u16 side:1; u16 rest:15; u16 pad[3]; u16 card; u16 cards[2]; u16 count; };
struct node;
struct Node;
struct Record { u32 card:13; u32 bit:1; u32 pad:8; u32 value:8; u32 rest:2; };
extern struct { char pad[0x5a8]; int state, side, index; } gOv002_Chain;
extern struct { char pad[0xd94]; u32 cur; } data_ov002_022d016c;
extern struct { char pad[0xb0]; u16 value; } gOv002_DuelRequestAndReply;
extern char gOv002_Duel_SlotActive[];
extern struct Record gOv002_CardListCards[];
extern int Card_GetDeckLimit(int id);
extern int Card_IsMonster(int x);
extern int Card_IsSpecialSummonOnly(int a);
extern int Card_CanSpecialSummonByEffect(int a);
extern int Ov002_FindCard(u32 a);
extern int Ov002_GetSlotCardId(int a, int b);
extern int Ov002_CountOwnedOnFieldAndInGrave(int a, int b);
extern int Ov002_CountFreeMonsterZones(int a);
extern int Ov002_CanSpecialSummon(int a);
extern void Ov002_SendHandCardToGrave(int, void *, int);
extern void Ov002_QueueShowTargetSlot(int a, int b);
extern void Ov002_SendDeckCardsToGraveOrRemoveById(int a, int b, int c, int d);
extern void Ov002_QueueSetHandOpen(int a, int b);
extern void Ov002_QueueDeckShuffle(int a);
extern void Ov002_BeginEventGroup(void);
extern void Ov002_EndEventGroup(void);
extern u16 Ov002_GetTargetSlot(struct node *a, int b);
extern int Ov002_IsTargetStillThere(struct Node *a, int b, int *c);
extern int Ov002_ListCards(int a, int b, int c);
extern void Ov002_RequestChooseEffectTarget(int a, int b, int c);
extern void Ov002_RequestShowOtherDeck(int a);

extern void Ov002_RequestCardPromptWithValue(int a, int b, int c);
extern int Ov002_FilterInfernoRecklessSummonMonster(u32 a, int b, int c);
extern void Ov002_StartSpecialSummon(int a, struct Record *b, int c, int d, u32 e);
int Ov002_ResolveInfernoRecklessSummon(struct Self *self) {
 int n = gOv002_Chain.side;
 int player = n ^ self->side;
 switch (gOv002_Chain.state) {
 case 0x80:
  self->cards[0] = 0;
  self->cards[1] = 0;
  if (Ov002_CanSpecialSummon(1-self->side) && Ov002_CountFreeMonsterZones(1-self->side)) {
   int i;
   data_ov002_022d016c.cur = 1-self->side;
   for (i=0;i<=4;i++) {
    if (Ov002_FilterInfernoRecklessSummonMonster(1-self->side,i,0)) {
     Ov002_RequestChooseEffectTarget(1-self->side,self->id,0);
     return 0x7f;
    }
   }
  }
  return 0x7e;
 case 0x7f:
  Ov002_QueueShowTargetSlot((u8)gOv002_DuelRequestAndReply.value,(u8)(gOv002_DuelRequestAndReply.value>>8));
  self->cards[1] = Ov002_GetSlotCardId((u8)gOv002_DuelRequestAndReply.value,(u8)(gOv002_DuelRequestAndReply.value>>8));
  return 0x7e;
 case 0x7e:
  if (Ov002_CanSpecialSummon(self->side) && Ov002_CountFreeMonsterZones(self->side) && Ov002_IsTargetStillThere((struct Node *)self,0,0)) {
   int v = Ov002_GetTargetSlot((struct node *)self,0);
   int a = (u8)v;
   int b = (u8)((u16)v >> 8);
   int id = Ov002_GetSlotCardId(a,b);
   if (*(u16 *)(gOv002_Duel_SlotActive+(a&1)*0x868+(short)b*0x14) && Card_IsMonster(id) && Card_CanSpecialSummonByEffect(id))
    self->cards[0] = Ov002_GetSlotCardId(a,b);
  }
  Ov002_BeginEventGroup();
  gOv002_Chain.side = 0;
  return 0x7d;
 case 0x7d:
  self->card = self->cards[n];
  if (!self->card) return 0x64;
  self->count = Ov002_ListCards(player,self->id,self->card);
  gOv002_Chain.index = 0;
  if (!self->count) {
   Ov002_RequestCardPromptWithValue(player,self->id,0);
   return 0x78;
  }
  if (Ov002_CountFreeMonsterZones(player) >= self->count) return 0x7c;
  Ov002_RequestCardPromptWithValue(player,self->id,1);
  return 0x7a;
 case 0x7c:
  if (gOv002_Chain.index < self->count) {
   struct Record *p = &gOv002_CardListCards[gOv002_Chain.index];
   int mode = player!=self->side?2:0;
   Ov002_StartSpecialSummon(player,p,1,mode,0);
   gOv002_Chain.index++;
   return 0x7c;
  }
  return 0x78;
 case 0x7a:
  if (gOv002_Chain.index < self->count) {
   struct Record *p = &gOv002_CardListCards[gOv002_Chain.index];
   if ((u8)((u16)Ov002_FindCard(p->value*2+p->bit)>>8)==11)
    Ov002_SendHandCardToGrave(player,p,0);
   gOv002_Chain.index++;
   return 0x7a;
  }
  Ov002_SendDeckCardsToGraveOrRemoveById(player,self->card,1,player!=self->side?1:0);
  return 0x78;
 case 0x78:
  {
   int num = Ov002_CountOwnedOnFieldAndInGrave(player,self->card);
   if (num >= Card_GetDeckLimit(self->card)) return 0x75;
   if (Card_IsSpecialSummonOnly(self->card)) return 0x75;
   Ov002_QueueSetHandOpen(player,1);
   return 0x77;
  }
 case 0x77:
  Ov002_RequestShowOtherDeck(1-player);
  return 0x76;
 case 0x76:
  Ov002_QueueSetHandOpen(player,0);
  return 0x75;
 case 0x75:
  Ov002_QueueDeckShuffle(player);
  return 0x64;
 case 0x64:
  if (++gOv002_Chain.side < 2) return 0x7d;
  Ov002_EndEventGroup();
  return 0;
 }
 return 0;
}



#include "adapter.h"

GX_TRIGGER(Ov002_ResolveInfernoRecklessSummon)
