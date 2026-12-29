#include "game/ov002_duel.h"

struct Self { u16 id; u16 side:1, rest:15; u16 pad:2, blocked:1, rest4:13; u16 gap[2]; u16 card, value, count; };
struct node; struct Node;
struct State { char pad[0x5a8]; int state, count; };
extern struct State gOv002_Chain;

extern int gOv002_CardListCards[];
extern int gOv002_PlayerTypes[];
extern u16 Ov002_GetTargetSlot(struct node *, int);
extern int Ov002_IsTargetStillThere(struct Node *, int, int *);
extern int Ov002_EffectStillFitsSlot(void *, int, int);
extern int Ov002_ReturnSlotToDeck(void *, int, int);
extern int Ov002_PassesRevivalMarkCheck(Ov002CardWord *);
extern int Ov002_GetFusionMaterialCount(int);
extern int Ov002_ListCards(int, int, int);
extern int Ov002_CheckFusionMaterialArray(int, int, int *);
extern int Ov002_CountActiveCards(int);
extern int Ov002_CountActiveCardsOf(int, int, int);
extern int Ov002_FindInGrave(int, int);
extern int Ov002_CanSpecialSummonFromGrave(int, int, int);
extern int Ov002_CanSpecialSummon(int a);
extern int Ov002_CountFreeMonsterZones(int);
extern int Ov002_AskYesNo(int);
extern void Ov002_BeginEventGroup(void);
extern void Ov002_StartSpecialSummonAskPosition(int side, void *p, int c, int d);
extern void Ov002_EndEventGroup(void);
int Ov002_ResolveDeFusion(struct Self *self) {
 int lo, hi;
 int raw = Ov002_GetTargetSlot((struct node *)self, 0);
 lo = (u8)raw;
 hi = (u8)((u16)raw >> 8);
 if (self->blocked) return 0;
 switch (gOv002_Chain.state) {
 case 0x80: {
  Ov002Slot *row;
  int required;
  if (!Ov002_IsTargetStillThere((struct Node *)self,0,0)) return 0;
  if (!Ov002_EffectStillFitsSlot(self,lo,hi)) return 0;
  row = gOv002_Duel.players[lo & 1].slots;
  self->card = row[hi].card.id;
  self->value = row[hi].card.index * 2 + row[hi].card.player;
  Ov002_ReturnSlotToDeck(self,lo,hi);
  if (!Ov002_PassesRevivalMarkCheck(&row[hi].card)) return 0;
  required = Ov002_GetFusionMaterialCount(self->card);
  self->count = Ov002_ListCards(self->side,self->id,self->value);
  if (self->count < required) return 0;
  if (!Ov002_CheckFusionMaterialArray(self->card,self->count,gOv002_CardListCards)) return 0;
  if (Ov002_CountActiveCards(0x159d)) {
   if (!Ov002_CountActiveCardsOf(self->side,0x158b,-1)) return 0;
  }
  return 0x7f;
 }
 case 0x7f: {
  int i;
  int count = self->count;
  Ov002Slot *p;
  i=0;
  if (count > 0) {
  p = (Ov002Slot *)gOv002_CardListCards;
  do {
   int slot = Ov002_FindInGrave(self->side,p->card.index*2+p->card.player);
   if (!Ov002_CanSpecialSummonFromGrave(self->side,self->side,slot)) return 0;
   i++;
   p=(Ov002Slot *)((char *)p+4);
  } while (i<count);
  }
  if (!Ov002_CanSpecialSummon(self->side)) return 0;
  if (Ov002_CountFreeMonsterZones(self->side)<count) return 0;
  if (gOv002_PlayerTypes[self->side]==1) gOv002_Duel.dialogResult=1;
  else Ov002_AskYesNo(0x59);
  return 0x7d;
 }
 case 0x7d:
  if (!gOv002_Duel.dialogResult) return 0;
  gOv002_Chain.count=0;
  Ov002_BeginEventGroup();
  return 0x7c;
 case 0x7c: {
  int count=self->count;
  Ov002_StartSpecialSummonAskPosition(self->side,&gOv002_CardListCards[gOv002_Chain.count],1,0);
  gOv002_Chain.count++;
  return gOv002_Chain.count<count ? 0x7c : 0x7b;
 }
 case 0x7b: Ov002_EndEventGroup(); return 0;
 default: return 0;
 }
}

#include "adapter.h"

GX_TRIGGER(Ov002_ResolveDeFusion)
