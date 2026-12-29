#include "game/ov002_duel.h"

struct Ov002287Self { u16 f_0; u16 f2_b0:1; u16 :15; u16 f_4; };
struct Self { u16 id; u16 side:1; u16 slot:5; u16 category:6; u16 mode:2; u16 rest:2; };
struct State { char pad[0x5a8]; int state; int choice; };
extern struct State gOv002_Chain;

extern int gOv002_PlayerTypes[];
extern int Ov002_ResolveReviveSelf(struct Ov002287Self *self);
extern int Ov002_AiChooseDeckCardKind(unsigned int player);
extern int Ov002_AskFromFourOptions(int self,int a,int b,int c,int d,unsigned int flags);
extern void Ov002_RequestShowSelection(int arg0,int arg1,int arg2);
extern void Ov002_RequestCardListChoice(int arg0,int arg1,int arg2);
extern void Ov002_QueueRemoveFromPlayOrSendToGrave(int arg0,int idx,int arg2);
extern void Ov002_ShowPrompt(int a,int b);
extern void Ov002_RequestShowOtherDeck(int arg0);
extern void Ov002_QueueDeckShuffle(int arg0);
int Ov002_ResolveReviveOrSendChosenDeckKind(struct Self *self) {
 if (self->category==2) return Ov002_ResolveReviveSelf((struct Ov002287Self *)self);
 switch(gOv002_Chain.state) {
 case 0x80:
  if (!gOv002_Duel.players[(1-self->side)&1].deckCount) return 0;
  if (gOv002_PlayerTypes[self->side]==1) {
   gOv002_Duel.dialogResult=Ov002_AiChooseDeckCardKind(1-self->side);
  } else {
   Ov002_AskFromFourOptions(0x104,0x1b8,0x1b9,0x1ba,0,0xf);
  }
  return 0x7f;
 case 0x7f:
  gOv002_Chain.choice=gOv002_Duel.dialogResult;
  Ov002_RequestShowSelection(1-self->side,self->id,gOv002_Duel.dialogResult);
  return 0x7e;
 case 0x7e:
  Ov002_RequestCardListChoice(1-self->side,self->id,gOv002_Chain.choice);
  return 0x7d;
 case 0x7d:
  if (gOv002_Duel.replyValues[0]) {
   Ov002_QueueRemoveFromPlayOrSendToGrave(1-self->side,gOv002_Duel.replyValues[1],1);
   return 0x7b;
  }
  Ov002_ShowPrompt(self->side,0xd);
  return 0x7c;
 case 0x7c:
  Ov002_RequestShowOtherDeck(self->side);
  return 0x7b;
 case 0x7b:
  Ov002_QueueDeckShuffle(1-self->side);
  return 0;
 }
 return 0;
}

#include "adapter.h"

GX_TRIGGER(Ov002_ResolveReviveOrSendChosenDeckKind)
