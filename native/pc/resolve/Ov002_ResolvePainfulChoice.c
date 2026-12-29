#include "game/ov002_duel.h"

struct F02201a40_F2 { u16 bit0:1; u16 pad:5; u16 tag6:6; u16 rest:4; };
struct F02201a40_Self { u16 f0; struct F02201a40_F2 f2; u16 low:2; u16 blocked:1; u16 high:13; };
struct State { char pad[0x5a8]; int mode; };
extern struct State gOv002_Chain;

extern char *Card_GetName(int);
extern void Ov002_ShowPrompt(int a,int b);
extern void pc_request_name(int, const char *);
extern void Ov002_OpenCardList(int player,int phase,int card,int arg);
extern void *Ov002_GetCardWordByCopy(int);
extern int Ov002_AddDeckCardToHand(int, void *);
extern void Ov002_SendDeckTopToGrave(int a, int b, int c);
extern void Ov002_QueueReorderDeckCardFromList(int arg0);
extern void Ov002_QueueDeckShuffle(int arg0);
extern int Ov002_CanActivateWithFiveListableCards(struct F02201a40_Self *self,int arg1);
extern void Ov002_RequestChoiceFromSuppliedCards(int arg0,int arg1,const u16 *arg2,int arg3);
int Ov002_ResolvePainfulChoice(struct F02201a40_Self *self,int arg1) {
 u16 cards[5];
 int i;
 if(self->blocked) return 0;
 switch(gOv002_Chain.mode) {
 case 0x80:
  if(!Ov002_CanActivateWithFiveListableCards(self,arg1)) return 0;
  Ov002_ShowPrompt(self->f2.bit0,0x2b); return 0x7f;
 case 0x7f:
  Ov002_OpenCardList(self->f2.bit0,0xb,self->f0,0); return 0x7e;
 case 0x7e:
  Ov002_QueueReorderDeckCardFromList(self->f2.bit0); return 0x7d;
 case 0x7d:
  for(i=0;i<5;i++) cards[i]=gOv002_Duel.players[self->f2.bit0 & 1].deck[i].id;
  Ov002_RequestChoiceFromSuppliedCards(1-self->f2.bit0,self->f0,cards,5); return 0x7c;
 case 0x7c:
  pc_request_name(self->f2.bit0, Card_GetName(gOv002_Duel.replyValues[0])); return 0x7b;
 case 0x7b:
  Ov002_AddDeckCardToHand(self->f2.bit0,Ov002_GetCardWordByCopy(gOv002_Duel.replyValues[1])); return 0x7a;
 case 0x7a:
  Ov002_SendDeckTopToGrave(self->f2.bit0,4,0); return 0x64;
 case 0x64:
  Ov002_QueueDeckShuffle(self->f2.bit0); return 0x63;
 }
 return 0;
}

#include "adapter.h"

GX_CONTEXT_FLAG(Ov002_ResolvePainfulChoice)
