#include "request/request.h"
#include "dialog_text.h"
#include "prompt_text.h"

typedef struct { u16 id; u16 a:1; u16 b:13; u16 c:1; u16 d:1; } S021ff3bc;
struct State { char pad[0x5a8]; int state, count, selected; };
extern struct State gOv002_Chain;

extern int gOv002_PlayerTypes[];
extern char *Card_GetTypeName(int);
extern char *Card_GetAttributeName(int);
extern unsigned int Card_GetAttribute(int);
extern void Ov002_ShowPrompt(int,int);
extern int Ov002_AskYesNo(int);
extern int Ov002_FindFreeMonsterZone(int);

extern void Ov002_BeginEventGroup(void);
extern void Ov002_EndEventGroup(void);
extern int Ov002_CanActivateSummonFromHandList(S021ff3bc *, int);
extern int Ov002_GetOwnListableHandAction(int,int,int);
extern void Ov002_StartKind7LocalSelection(int);
extern int Ov002_IsTargetPicked(void);
extern void Ov002_StartSpecialSummonAskPosition(int,void *,int,int);
int Ov002_ResolveSpecialSummonFromHand(S021ff3bc *self, int arg1) {
 int player=self->a ^ self->c;
 int count=1;
 char buf[0x100];
 switch (self->id) {
 case 0x12ca: count=2; break;
 case 0x16fd: count=5; break;
 }
 switch(gOv002_Chain.state) {
 case 128: {
  int result;
  gOv002_Chain.count=0;
  result=Ov002_CanActivateSummonFromHandList(self,arg1);
  if (!result) return 0;
  Ov002_BeginEventGroup();
  return 127;
 }
 case 127:
  if (!Ov002_CanActivateSummonFromHandList(self,arg1)) return 100;
  if (gOv002_PlayerTypes[self->a]==1) {
   gOv002_Duel.dialogResult=1;
  } else if (gOv002_Chain.count==0) {
   int type=0;
   int attr=0;
   switch(self->id) {
   case 0x12a4: type=10; break;
   case 0x12ca: type=1; break;
   case 0x153b: type=2; break;
   case 0x1572: attr=2; break;
   case 0x16f6: type=4; break;
   case 0x1715: type=9; break;
   case 0x1879: type=1; break;
   case 0x19ac: type=7; break;
   case 0x1a2b: case 0x1a2c: case 0x1a2d: case 0x1a2e: attr=Card_GetAttribute(self->id); break;
   case 0x1a31: type=17; break;
   case 0x1aa1: type=9; break;
   }
   if (type || attr) {
    if (type) pc_expand_text(buf, DialogText_Get(0x24), "%s", Card_GetTypeName(type));
    if (attr) pc_expand_text(buf, DialogText_Get(0x24), "%s", Card_GetAttributeName(attr));
    pc_request_text(self->a, buf);
   } else Ov002_ShowPrompt(player,0x11e);
   gOv002_Duel.dialogResult=1;
  } else Ov002_AskYesNo(0x23);
  return 126;
 case 126:
  if (!gOv002_Duel.dialogResult) return 100;
  if (gOv002_PlayerTypes[player]==1) Ov002_AiPickTarget(player,self->id,Ov002_GetOwnListableHandAction);
  else Ov002_StartKind7LocalSelection(pc_request_reference(Ov002_GetOwnListableHandAction));
  return 125;
 case 125:
  if (Ov002_IsTargetPicked()) {
   int slot=gOv002_Duel.selectedIndex;
   int special=0;
   Ov002CardWord *cards;
   if (self->id==0x165b) special=1;
   gOv002_Chain.selected=Ov002_FindFreeMonsterZone(player);
   cards=gOv002_Duel.players[player & 1].hand;
   Ov002_StartSpecialSummonAskPosition(player,&cards[slot],1,(u16)special|((unsigned)self->id<<16));
   if (++gOv002_Chain.count>=count) return 100;
  }
  return 127;
 case 100:
  Ov002_EndEventGroup();
  return 0;
 }
 return 0;
}

#include "adapter.h"

GX_CONTEXT_FLAG(Ov002_ResolveSpecialSummonFromHand)
