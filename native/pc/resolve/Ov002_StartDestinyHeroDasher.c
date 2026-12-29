#include "game/ov002_duel.h"

typedef struct {
 unsigned short id;
 unsigned short side:1, index:5, rest:10;
 unsigned short pad4:6, slot:9, rest4:1;
 unsigned short f6, result;
} Self;
typedef struct { char pad[0x5b4]; int state; } State;
extern State gOv002_Chain;
extern int gOv002_PlayerTypes[];

extern int Ov002_CanActivateSummonFromHandList(Self *p, int unused1);
extern int Ov002_AiAnswerEffectPrompt(Self *p);
extern int Ov002_AskYesNoAboutCard(int self, int idx);
extern void Ov002_QueueCardActivation(int arg0, int arg1, int idx);
extern int Ov002_CountListableCards(int side, int arg1, int arg2);
extern void Ov002_ShowPrompt(int a, int b);
#include "request/request.h"
extern void Ov002_StartKind7LocalSelection(int arg0);
extern int Ov002_IsTargetPicked(void);
extern void Ov002_QueueShowHandCard(int arg0, int arg1);
extern void Ov002_AddPlayerEffect(int player, int a, int b, int c);
extern int Ov002_GetOwnListableHandAction(int a, int b, int c);
int Ov002_StartDestinyHeroDasher(Self *p, int arg1) {
 unsigned int i;
 int last, count;
 switch(gOv002_Chain.state) {
 case 0:
  if(Ov002_CanActivateSummonFromHandList(p,arg1)==0) return -1;
  if(gOv002_PlayerTypes[p->side]==1) gOv002_Duel.dialogResult=Ov002_AiAnswerEffectPrompt(p);
  else Ov002_AskYesNoAboutCard(250,p->slot);
  gOv002_Chain.state++;
  return 0;
 case 1:
  if(gOv002_Duel.dialogResult==0) return -1;
  Ov002_QueueCardActivation(p->side,p->index,p->slot);
  count=0;
  i=0;
  if(i<gOv002_Duel.players[p->side & 1].handCount) {
   do {
    if(Ov002_CountListableCards(p->side,p->id,i)!=0) { last=i; count++; }
    i++;
   } while(i<gOv002_Duel.players[p->side & 1].handCount);
  }
  if(count==0) return -1;
  if(count==1) {
   p->result=gOv002_Duel.players[p->side & 1].hand[last].player + gOv002_Duel.players[p->side & 1].hand[last].index*2;
   gOv002_Chain.state=4;
   return 0;
  }
  gOv002_Chain.state++;
  return 0;
 case 2:
  Ov002_ShowPrompt(p->side,0x11e);
  if(gOv002_PlayerTypes[p->side]==1) Ov002_AiPickTarget(p->side,p->id,Ov002_GetOwnListableHandAction);
  else Ov002_StartKind7LocalSelection(pc_request_reference(Ov002_GetOwnListableHandAction));
  gOv002_Chain.state++;
  return 0;
 case 3:
  if(Ov002_IsTargetPicked()!=0) {
   p->result=gOv002_Duel.players[gOv002_Duel.selectedPlayer & 1].hand[gOv002_Duel.selectedIndex].player + gOv002_Duel.players[gOv002_Duel.selectedPlayer & 1].hand[gOv002_Duel.selectedIndex].index*2;
   gOv002_Chain.state++;
   return 0;
  }
  gOv002_Chain.state--;
  return 0;
 case 4:
  Ov002_QueueShowHandCard(p->side,p->result);
  Ov002_AddPlayerEffect(p->side,p->id,5,p->slot);
  return 1;
 }
 return 0;
}

#include "adapter.h"
GX_CONTEXT_FLAG(Ov002_StartDestinyHeroDasher)
