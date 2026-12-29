#include "game/ov002_duel.h"

struct Self { u16 id; u16 owner:1; u16 slot:5; u16 category:6; u16 mode:2; u16 side:1; u16 rest:1; };
struct State { char p0[0x494]; u32 start; u16 ring[128]; char p1[0x10]; int state; int result; char p2[0xec]; int id; int number; u32 total; int sum; u32 count; int flag; int kinds[5]; };
extern struct State gOv002_Chain;
extern u16 gOv002_ExtraTargets[];

extern int Card_GetAttack(int);
extern void Ov002_ShowPrompt(int,int);
extern void Ov002_OpenCardList(int,int,int,int);
extern int *Ov002_GetChosenListCard(void);
extern void Ov002_SelectListCardByOrder(int);
extern int Ov002_GetCurrentTurnEffectValue(int,int,int);
extern int Ov002_FindInExtraDeckById(int,int);
extern int Ov002_CountActiveCards(int);
extern int Ov002_FindFreeMonsterZone(int);
extern void Ov002_QueueCommand(u16,u16,u16,u16);
extern void Ov002_QueueAddSlotEffect(int arg0, int arg1, unsigned short arg2, int arg3, unsigned short arg4);
extern void Ov002_SendDeckCardsToGraveOrRemoveById(int,int,int,int);
extern void Ov002_QueueRemoveFromPlayOrSendToGrave(int,int,int);
extern void Ov002_QueueDeckShuffle(int);
extern void Ov002_BeginEventGroup(void);
extern void Ov002_EndEventGroup(void);
extern int Ov002_CanActivateSpecialSummonWithFreeZone(struct Self *,int);
extern int Ov002_GetFusionMaterialCount(int);
extern void Ov002_LoadFusionRequirements(void);
extern int Ov002_MatchFusionMaterialCard(int,int);
/* Original passes the player value as the opaque callback context. */
extern int Ov002_CountListableCards(int self, int arg1, int arg2);
extern void Ov002_RequestShowOtherDeck(int);
extern void Ov002_RequestShowSelection(int,int,int);
extern void Ov002_StartSpecialSummonAskPosition(int side, void *p, int c, int d);
#include "dialog_text.h"
extern void pc_request_text(int, const char *);
extern void pc_request_number(char out[256], const char *, int);
int Ov002_ResolveDelayedFusionFromDeck(struct Self *self,int arg1) {
 char text[256];
 int player=self->owner ^ self->side;
 if (self->mode==0) {
 switch (gOv002_Chain.state) {
 case 0x80:
 if (!gOv002_Duel.players[self->owner & 1].extraCount) return 0;
 if (!gOv002_Duel.players[self->owner & 1].deckCount) return 0;
 if (Ov002_CountListableCards(player,self->id,0)==0) {
 Ov002_ShowPrompt(player,0x122); return 0x6e;
 }
 Ov002_ShowPrompt(self->owner,0x5b); return 0x7f;
 case 0x7f: Ov002_OpenCardList(player,6,self->id,0); return 0x7e;
 case 0x7e: {
 Ov002CardWord *p;
 gOv002_Chain.id=((Ov002CardWord *)Ov002_GetChosenListCard())->id;
 p=(Ov002CardWord *)Ov002_GetChosenListCard();
 gOv002_Chain.number=((Ov002CardWord *)Ov002_GetChosenListCard())->index*2+p->player;
 gOv002_Chain.total=Ov002_GetFusionMaterialCount(gOv002_Chain.id);
 gOv002_Chain.flag=1;
 gOv002_Chain.count=0;
 Ov002_LoadFusionRequirements();
 Ov002_RequestShowSelection(1-player,self->id,gOv002_Chain.id);
 return 0x7d;
 }
 case 0x7d:
 if (gOv002_Chain.id==0x1a4e) Ov002_ShowPrompt(player,0x5c);
 else {
  pc_request_number(text, DialogText_Get(12), gOv002_Chain.total);
  pc_request_text(player, text);
 }
 return 0x7c;
 case 0x7c: {
 u32 left;
 int id=gOv002_Chain.id;
 if (id==0x1a4e && gOv002_Chain.count>=2) {Ov002_OpenCardList(player,0x48,self->id,id);return 0x7b;}
 if (id==0x157e) {Ov002_OpenCardList(player,0xb,self->id,id);return 0x7b;}
 left=gOv002_Chain.total-gOv002_Chain.count;
 if (left==(u32)Ov002_CountListableCards(player,self->id,id)) {
 if (left>=0x20) left=0x20;
 Ov002_OpenCardList(player,left+6,self->id,gOv002_Chain.id); return 0x7b;
 } else Ov002_OpenCardList(player,6,self->id,gOv002_Chain.id);
 return 0x7b;
 }
 case 0x7b: {
 u32 i=0,n=gOv002_Duel.dialogResult;
 for (;i<n;i++) {
 Ov002CardWord *p;
 Ov002_SelectListCardByOrder(i+1);
 Ov002_MatchFusionMaterialCard(((Ov002CardWord *)Ov002_GetChosenListCard())->id,1);
 p=(Ov002CardWord *)Ov002_GetChosenListCard();
 gOv002_Chain.ring[(gOv002_Chain.start+gOv002_Chain.count)&0x7f]=((Ov002CardWord *)Ov002_GetChosenListCard())->index*2+p->player;
 gOv002_Chain.count++;
 n=gOv002_Duel.dialogResult;
 }
 if (gOv002_Chain.count<gOv002_Chain.total) return 0x7c;
 if (gOv002_Chain.id==0x1a4e) {
 if (gOv002_Chain.count==2 && gOv002_Chain.count-n<2) {
 gOv002_Chain.kinds[1]=7;
 if (Ov002_CountListableCards(player,self->id,gOv002_Chain.id)) return 0x7c;
 }
 gOv002_Chain.total=gOv002_Chain.count;
 }
 return 0x7a;
 }
 case 0x7a:
 gOv002_Chain.total=gOv002_Chain.count;
 gOv002_Chain.count=0;
 Ov002_BeginEventGroup();
        /* fall through */
 case 0x79:
 if (gOv002_Chain.count<gOv002_Chain.total) {
 int card=gOv002_ExtraTargets[(gOv002_Chain.start+gOv002_Chain.count)&0x7f];
 Ov002_QueueRemoveFromPlayOrSendToGrave(player,card,0);
 Ov002_QueueAddSlotEffect(self->owner,self->slot,self->id,3,card);
 gOv002_Chain.count++;
 return 0x79;
 }
 Ov002_EndEventGroup();
 Ov002_QueueAddSlotEffect(self->owner,self->slot,self->id,0x41,(u16)gOv002_Chain.id);
 return 0x6d;
 case 0x6e: Ov002_RequestShowOtherDeck(1-player);return 0x6d;
 case 0x6d: Ov002_QueueDeckShuffle(player);return 0;
 }
 } else {
 switch (gOv002_Chain.state) {
 case 0x80: {
 int idx;
 Ov002CardWord *card;
 u32 next;
 gOv002_Chain.id=Ov002_GetCurrentTurnEffectValue(self->owner,self->slot,self->id);
 idx=Ov002_FindInExtraDeckById(player,gOv002_Chain.id);
 if (idx<0) return 0;
 card=&gOv002_Duel.players[player&1].extra[idx];
 gOv002_Chain.number=card->index*2+card->player;
 gOv002_Chain.total=0;
 gOv002_Chain.sum=0;
 if (!Ov002_CanActivateSpecialSummonWithFreeZone(self,arg1) || Ov002_CountActiveCards(0x197a)) {
 Ov002_SendDeckCardsToGraveOrRemoveById(self->owner,gOv002_Chain.id,0,0);return 0;
 }
 next=gOv002_Duel.players[self->owner&1].slots[self->slot].chain;
 while (next) {
 Ov002Node *p = &gOv002_Duel.nodes[next];
 int number;
 next=p->next;
 if (p->kind==3 && p->pair==self->id) {
 number=p->value;
 if (gOv002_Chain.id==0x18fb) gOv002_Chain.sum+=Card_GetAttack(gOv002_Duel.records[number].id);
 gOv002_Chain.ring[(gOv002_Chain.start+gOv002_Chain.total)&0x7f]=number;
 Ov002_QueueCommand((u16)((player?0x8000:0)|0x4c),0x10,(u16)gOv002_Chain.total,(u16)number);
 gOv002_Chain.total++;
 }
 }
 Ov002_QueueCommand((u16)((player?0x8000:0)|0x4d),(u16)gOv002_Chain.id,(u16)gOv002_Chain.number,(u16)gOv002_Chain.total);
 gOv002_Chain.result=Ov002_FindFreeMonsterZone(player);
 Ov002_StartSpecialSummonAskPosition(player,card,1,(self->id<<16)|1);
 return 0x7f;
 }
 case 0x7f:
 Ov002_QueueAddSlotEffect(player,gOv002_Chain.result,(u16)((unsigned char)self->owner|((unsigned char)self->slot<<8)),7,0);
 return 0;
 }
 }
 return 0;
}

#include "adapter.h"

GX_CONTEXT_FLAG(Ov002_ResolveDelayedFusionFromDeck)
