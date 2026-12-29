#include "request/request.h"

struct node { u16 id; u16 side:1; u16 rest:15; u16 pad[4]; u16 result; };
struct Node;
extern struct { char pad[0x5a8]; int mode; } gOv002_Chain;
extern int gOv002_PlayerTypes[];

extern int Ov002_IsTargetStillThere(struct Node *, int, int *);
extern u16 Ov002_GetTargetSlot(struct node *, int);
extern int Ov002_EffectStillFitsSlot(void *, int, int);
extern int Ov002_GetSlotLevel(int player, int slot);
extern int Ov002_GetOwnListableHandAction(int, int, int);
extern void Ov002_ShowPrompt(int, int);
extern void Ov002_StartKind7LocalSelection(int);
extern int Ov002_IsTargetPicked(void);
extern void Ov002_StartSpecialSummonAskPosition(int side, void *p, int c, int d);
int Ov002_ResolveARivalAppears(struct node *self) {
 int v, lo, hi;
 switch (gOv002_Chain.mode) {
 case 0x80:
  if (Ov002_IsTargetStillThere((struct Node *)self,0,0)) {
   v=Ov002_GetTargetSlot(self,0);
   lo=v & 0xff;
   hi=((u16)v >> 8) & 0xff;
   if (Ov002_EffectStillFitsSlot(self,lo,hi)) {
    self->result=Ov002_GetSlotLevel(lo,hi);
    return 0x7f;
   }
  }
  return 0;
 case 0x7f:
  if (gOv002_PlayerTypes[self->side]==1) {
   Ov002_AiPickTarget(self->side,self->id,Ov002_GetOwnListableHandAction);
  } else {
   Ov002_ShowPrompt(self->side,0x11e);
   Ov002_StartKind7LocalSelection(pc_request_reference(Ov002_GetOwnListableHandAction));
  }
  return 0x7e;
 case 0x7e:
  if (!Ov002_IsTargetPicked()) return 0x7f;
  Ov002_StartSpecialSummonAskPosition(self->side,&gOv002_Duel.players[self->side & 1].hand[gOv002_Duel.selectedIndex],1,self->id << 16);
  return 0;
 }
 return 0;
}

#include "adapter.h"

GX_TRIGGER(Ov002_ResolveARivalAppears)
