#include "game/ov002_duel.h"

typedef struct Card {
 u16 id;
 u16 side:1; u16 index:5; u16 unused:10;
 u16 flag0:2; u16 disabled:1; u16 flags:13;
} Card;
extern char gOv002_Chain[];
extern int gOv002_PlayerTypes[];

#include "commands/screen.h"
#include "dialog_text.h"
#include "prompt_text.h"
extern char *Card_GetName(int);
extern void pc_request_text(int, const char *);
extern void Ov002_ShowPrompt(int,int);
extern int Ov002_AskYesNo(int);
extern int Ov002_AskForCoinChoice(int);
extern void Ov002_OpenCardList(int,int,int,int);
extern int *Ov002_GetChosenListCard(void);
extern unsigned int Ov002_Random(unsigned int);
extern int Ov002_GetSlotAttack(int,int);
extern int Ov002_CanSpecialSummon(int a);
extern int Ov002_AddDeckCardToHand(int, void *);
extern int Ov002_CountSlotsWhere(void *self, int (*fn)());
extern unsigned Ov002_DestroySlots(void *, unsigned);
extern void Ov002_TributeOwnSlot(int,int);
extern int Ov002_DealEffectDamage(Card *,int,int);
extern void Ov002_QueueDeckShuffle(int);
extern int Ov002_FitsDarkMagicianTribute(void *,int,int);
extern int Ov002_ListCards(int,int,int);
extern int Ov002_CountListableCards(int, int, int);
#include "links/slot_selection.h"
extern int Ov002_IsTargetPicked(void);
extern void Ov002_RequestCoinToss(int,int,int,int);
extern void Ov002_StartSpecialSummonAskPosition(int side, void *p, int c, int d);
int Ov002_ResolveTimeWizard(Card *self) {
 char buf2[256],buf1[256],buf0[256];
 int i,sum;
 if(self->disabled) return 0;
 switch(*(int *)(gOv002_Chain+0x5a8)) {
 case 0x80:
  if(gOv002_PlayerTypes[self->side]==1) gOv002_Duel.dialogResult=Ov002_Random(2);
  else Ov002_AskForCoinChoice(0x38);
  return 0x7f;
 case 0x7f:
  Ov002_RequestCoinToss(self->side,self->index,1,gOv002_Duel.dialogResult);
  return 0x7e;
 case 0x7e:
  if(gOv002_Duel.replyValues[1]) {
   Ov002_DestroySlots(self,0x1f << ((1-self->side)*16));
   if(Ov002_CountListableCards(self->side,self->id,0)>0 && Ov002_CanSpecialSummon(self->side) && Ov002_CountSlotsWhere(self,Ov002_FitsDarkMagicianTribute)) return 0x78;
  } else {
   sum=0;
   for(i=0;i<5;i++) {
    if(gOv002_Duel.players[self->side & 1].slots[i].card.id) sum+=Ov002_GetSlotAttack(self->side,i);
   }
   Ov002_DestroySlots(self,0x1f << (self->side*16));
   Ov002_DealEffectDamage(self,self->side,sum>>1);
  }
  return 10;
 case 0x78:
  if(gOv002_PlayerTypes[self->side]==1) gOv002_Duel.dialogResult=0;
  else {
   pc_expand_text(buf1, DialogText_Get(0x39), "%s", Card_GetName(0xfc9));
   pc_expand_text(buf2, buf1, "%s", Card_GetName(0x146e));
   pc_show_prompt_text(1, buf2, 0);
  }
  return 0x77;
 case 0x77:
  if(gOv002_Duel.dialogResult==0) return 10;
  pc_expand_text(buf0, DialogText_Get(0x13), "%s", Card_GetName(0xfc9));
  pc_request_text(self->side, buf0);
  Ov002_StartSlotSelection(self->side, 1, Ov002_FitsDarkMagicianTribute);
  return 0x6d;
 case 0x6d:
  if(Ov002_IsTargetPicked()==0) return 0x77;
  Ov002_TributeOwnSlot(gOv002_Duel.selectedPlayer,gOv002_Duel.selectedArea+gOv002_Duel.selectedIndex);
  return 0x64;
 case 0x64:
  Ov002_OpenCardList(self->side,6,self->id,0); return 0x63;
 case 0x63:
  Ov002_StartSpecialSummonAskPosition(self->side,Ov002_GetChosenListCard(),1,1); return 0x61;
 case 0x61:
  if(Ov002_ListCards(self->side,0x146e,0)<=0) return 10;
  Ov002_ShowPrompt(self->side,0x3c); return 0x60;
 case 0x60:
  Ov002_OpenCardList(self->side,6,0x146e,0); return 0x5f;
 case 0x5f:
  if(Ov002_AddDeckCardToHand(self->side,Ov002_GetChosenListCard())) Ov002_QueueDeckShuffle(self->side);
  return 10;
 }
 return 0;
}

#include "adapter.h"

GX_TRIGGER(Ov002_ResolveTimeWizard)
