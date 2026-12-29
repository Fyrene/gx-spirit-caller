#include "game/ov002_duel.h"

struct Ov002Self { u16 id; u16 player:1; u16 idx:5; u16 pad:6; u16 mode:2; u16 rest:2; u16 pad4:6; u16 value:9; u16 top:1; };
struct Node;
extern struct { char pad[0x5a8]; int state; } gOv002_Chain;

extern void Ov002_ShowPrompt(int a,int b);
extern void Ov002_OpenCardList(int player,int phase,int card,int arg);
extern int *Ov002_GetChosenListCard(void);
extern int Ov002_GetChosenListArea(void);
extern int Ov002_CountCopyEffects(int a,int b);
extern int Ov002_FindInDeckById(int player,int arg1);
extern int Ov002_CountMonsters(int arg0);
extern int Ov002_GetSlotAttack(int a,int b);
extern int Ov002_TryAddSlotEffect(struct Ov002Self *arg0,int arg1,int arg2,u16 arg3,u16 arg4,u16 arg5);
extern void Ov002_QueueAddSlotEffectForCopy(int arg0,int arg1,int arg2,unsigned short arg3);
extern int Ov002_ReturnGraveCardToHandOrExtra(struct Ov002Self *,int,int *);
extern int Ov002_AddDeckCardToHand(int, void *);
extern int Ov002_ReturnSlotToDeck(void *a,int b,int c);
extern void Ov002_QueueDeckShuffle(int arg0);
extern int Ov002_IsTargetStillThere(struct Node *self,int idx,int *out);
extern int Ov002_CountListableCards(int self,int arg1,int arg2);
extern int Ov002_EffectStillFitsSlot(void *arg0,int arg1,int arg2);
extern void Ov002_RequestShowOtherDeck(int arg0);
int Ov002_ResolveSearchOrScaleAttackByCopyCount(struct Ov002Self *self) {
 int n, packed, player, idx, total;
 if (self->mode == 2) {
  switch(gOv002_Chain.state) {
  case 0x80:
   n=Ov002_FindInDeckById(self->player,self->id);
   if(n>=0) {
    if(Ov002_AddDeckCardToHand(self->player,&gOv002_Duel.players[self->player&1].deck[n])) return 0x64;
   }
   Ov002_ShowPrompt(self->player,0x15);
   return 0x6f;
  case 0x6f:
   Ov002_RequestShowOtherDeck(1-self->player);
   return 0x64;
  case 0x64:
   Ov002_QueueDeckShuffle(self->player);
   return 0;
  }
 } else if(Ov002_CountCopyEffects(self->value,self->id)<3) {
  switch(gOv002_Chain.state) {
  case 0x80:
   if(Ov002_CountListableCards(self->player,self->id,0)==0) return 0;
   Ov002_ShowPrompt(self->player,0x5e);
   return 0x7f;
  case 0x7f:
   Ov002_OpenCardList(self->player,6,self->id,0);
   return 0x7e;
  case 0x7e:
   if(Ov002_GetChosenListArea()==0xe) Ov002_ReturnGraveCardToHandOrExtra(self,self->player,Ov002_GetChosenListCard());
   else Ov002_AddDeckCardToHand(self->player,Ov002_GetChosenListCard());
   return 0x7d;
  case 0x7d:
   {
    int v=self->value;
    int i=self->idx;
    int p=self->player;
    Ov002CardWord *row = &gOv002_Duel.players[p&1].slots[i].card;
    if(v!=row->index*2+row->player) return 0;
    Ov002_ReturnSlotToDeck(self,p,i);
    Ov002_QueueDeckShuffle(self->value&1);
    Ov002_QueueAddSlotEffectForCopy(self->value,self->id,5,0);
    return 0;
   }
  }
 } else if(Ov002_IsTargetStillThere((struct Node *)self,0,&packed)) {
  player=(u8)packed;
  idx=(u8)((u16)packed>>8);
  if(Ov002_EffectStillFitsSlot(self,player,idx)) {
   total=Ov002_GetSlotAttack(player,idx);
   total=total*Ov002_CountMonsters(1-self->player)/10;
   if(total>0xffff) total=0xffff;
   Ov002_TryAddSlotEffect(self,player,idx,self->id,2,(u16)total);
  }
 }
 return 0;
}

#include "adapter.h"

GX_TRIGGER(Ov002_ResolveSearchOrScaleAttackByCopyCount)
