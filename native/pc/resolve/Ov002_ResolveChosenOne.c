typedef unsigned short u16;
typedef struct {
 u16 f0;
 u16 side:1; u16 rest2:15;
 u16 pad4:2; u16 blocked:1; u16 rest4:13;
 u16 low6:8; u16 count:8;
 u16 slots[3];
} State;
typedef struct { unsigned int id:13; unsigned int low:1; unsigned int pad:8; unsigned int high:8; unsigned int rest:2; } Card;
typedef struct { char pad[0x5a8]; int phase; int selected; } Global;
typedef struct { char pad[0xd78]; int result; } Command;
typedef struct { char pad[0xb0]; u16 id; } Selection;
extern Global gOv002_Chain;
extern char gOv002_Duel[];
extern Command data_ov002_022d016c;
extern Selection gOv002_DuelRequestAndReply;
#include "dialog_text.h"
extern char *Card_GetName(int);
extern void pc_request_text(int, const char *);
extern int pc_request_reference(int (*)(int, int, int));
extern int Card_IsMonster(int x);
extern void Ov002_ShowPrompt(int a,int b);
extern void pc_request_name(int, const char *);
extern unsigned int Ov002_Random(unsigned int x);
extern Card *Ov002_GetCardWordByCopy(int);
extern void Ov002_SendHandCardToGrave(int, void *, int);
extern void Ov002_QueueShowTargetCopy(int arg0,int arg1,int arg2);
extern int Ov002_CanActivateSummonOneWithTwoNonMonsters(State *p,int unused1);
extern int Ov002_GetHandActionByCardKind(int side,int kind,int slot);
extern void Ov002_StartKind7LocalSelection(int arg0);
extern void Ov002_StartKind9CardSelection(int arg0);
extern int Ov002_IsTargetPicked(void);
extern void Ov002_RequestChoiceFromSuppliedCards(int arg0,int arg1,const u16 *arg2,int arg3);
extern void Ov002_StartSpecialSummonAskPosition(int side, void *p, int c, int d);
extern void pc_request_number(char out[256], const char *, int);
int Ov002_ResolveChosenOne(State *self,int arg1) {
 char buf[0x100];
 int i,idx;
 u16 temp;
 Card *card;
 if(self->blocked) return 0;
 switch(gOv002_Chain.phase) {
 case 0x80:
  if(!Ov002_CanActivateSummonOneWithTwoNonMonsters(self,arg1)) return 0;
  self->count=0;
  Ov002_ShowPrompt(self->side,0x49);
  Ov002_StartKind7LocalSelection(pc_request_reference(Ov002_GetHandActionByCardKind));
  return 0x7f;
 case 0x7f:
  if(!Ov002_IsTargetPicked()) return 0x80;
  idx=data_ov002_022d016c.result;
  card=(Card *)(gOv002_Duel+(self->side&1)*0x868+0x120);
  Ov002_QueueShowTargetCopy(self->side,11,card[idx].high*2+card[idx].low);
  self->slots[self->count]=idx;
  self->count++;
  return 0x7e;
 case 0x7e:
  pc_request_number(buf, DialogText_Get(0x4b), 2);
  pc_request_text(self->side, buf);
  Ov002_StartKind7LocalSelection(pc_request_reference(Ov002_GetHandActionByCardKind));
  return 0x7d;
 case 0x7d:
  if(!Ov002_IsTargetPicked()) return 0x7e;
  idx=data_ov002_022d016c.result;
  card=(Card *)(gOv002_Duel+(self->side&1)*0x868+0x120);
  Ov002_QueueShowTargetCopy(self->side,11,card[idx].high*2+card[idx].low);
  self->slots[self->count]=idx;
  self->count++;
  return 0x7c;
 case 0x7c:
  Ov002_StartKind9CardSelection(pc_request_reference(Ov002_GetHandActionByCardKind));
  return 0x7b;
 case 0x7b:
  if(!Ov002_IsTargetPicked()) return 0x7c;
  idx=data_ov002_022d016c.result;
  card=(Card *)(gOv002_Duel+(self->side&1)*0x868+0x120);
  Ov002_QueueShowTargetCopy(self->side,11,card[idx].high*2+card[idx].low);
  self->slots[self->count]=idx;
  self->count++;
  return 0x7a;
 case 0x7a:
  for(i=2;i>0;i--) {
   idx=Ov002_Random(i+1);
   temp=self->slots[idx];
   self->slots[idx]=self->slots[i];
   self->slots[i]=temp;
  }
  Ov002_RequestChoiceFromSuppliedCards(1-self->side,self->f0,self->slots,3);
  return 0x79;
 case 0x79:
  card=(Card *)(gOv002_Duel+(self->side&1)*0x868);
  for(i=0;i<3;i++) {
   if(gOv002_DuelRequestAndReply.id==((Card *)((char *)card+0x120))[self->slots[i]].id) {
    gOv002_Chain.selected=i;
    break;
   }
  }
  card=(Card *)(gOv002_Duel+(self->side&1)*0x868+0x120);
  idx=self->slots[gOv002_Chain.selected];
  Ov002_QueueShowTargetCopy(self->side,11,card[idx].high*2+card[idx].low);
  return 0x78;
 case 0x78:
  card=(Card *)(gOv002_Duel+(self->side&1)*0x868);
  idx = self->slots[gOv002_Chain.selected];
  pc_request_name(self->side, Card_GetName(((Card *)((char *)card + 0x120))[idx].id));
  return 0x77;
 case 0x77:
  for(i=0;i<3;i++) {
   card=(Card *)(gOv002_Duel+(self->side&1)*0x868+0x120);
   idx=self->slots[i];
   self->slots[i]=card[idx].high*2+card[idx].low;
  }
  for(i=0;i<3;i++) {
   if(i==gOv002_Chain.selected) continue;
   card = Ov002_GetCardWordByCopy(self->slots[i]);
   Ov002_SendHandCardToGrave(self->side, card, 0);
  }
  return 0x76;
 case 0x76:
  card = Ov002_GetCardWordByCopy(self->slots[gOv002_Chain.selected]);
  if(Card_IsMonster(card->id)) Ov002_StartSpecialSummonAskPosition(self->side,card,1,0);
  else Ov002_SendHandCardToGrave(self->side,card,0);
  return 0;
 }
 return 0;
}

#include "adapter.h"

GX_CONTEXT_FLAG(Ov002_ResolveChosenOne)
