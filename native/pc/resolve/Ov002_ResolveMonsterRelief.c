#include "game/ov002_duel.h"

typedef struct { u16 w0; u16 bit0:1; u16 pad1:13; u16 bit14:1; u16 pad15:1; } S021ff3bc;
struct node { char pad[8]; u16 arr8[5]; u16 f18; };
struct Node;
struct State { char pad[0x5a8]; int state; int side; };
extern struct State gOv002_Chain;

extern int Ov002_ReturnSlotToHand(void *a, int b, int c);
extern int Ov002_CanActivateSummonFromHandList(S021ff3bc *p, int unused1);
extern u16 Ov002_GetTargetSlot(struct node *arg0, int arg1);
extern int Ov002_IsTargetStillThere(struct Node *self, int idx, int *out);
extern int Ov002_EffectStillFitsSlot(void *arg0, int arg1, int arg2);
extern void Ov002_RequestChooseHandCard(int arg0, int arg1);
extern void Ov002_StartSpecialSummonAskPosition(int side, void *p, int c, int d);
int Ov002_ResolveMonsterRelief(S021ff3bc *p, int unused) {
 switch (gOv002_Chain.state) {
 case 0x80:
  if (Ov002_IsTargetStillThere((struct Node *)p,0,0)) {
   int a,b;
   int pair=Ov002_GetTargetSlot((struct node *)p,0);
   a=(u8)pair;
   b=(u8)((u16)pair >> 8);
   if (Ov002_EffectStillFitsSlot(p,a,b)) {
    gOv002_Chain.side=gOv002_Duel.players[a&1].slots[b].card.player;
    Ov002_ReturnSlotToHand(p,a,b);
    return 0x7f;
   }
  }
  return 0;
 case 0x7f:
  p->bit14=(u16)(p->bit0 != gOv002_Chain.side);
  {
   int result=Ov002_CanActivateSummonFromHandList(p,unused);
   p->bit14=0;
   if (!result) return 0;
  }
  Ov002_RequestChooseHandCard(gOv002_Chain.side,p->w0);
  return 0x7e;
 case 0x7e:
  Ov002_StartSpecialSummonAskPosition(gOv002_Chain.side,&gOv002_Duel.players[gOv002_Chain.side&1].hand[gOv002_Duel.replyValues[0]],1,p->w0<<16);
  return 0;
 }
 return 0;
}

#include "adapter.h"

GX_CONTEXT_FLAG(Ov002_ResolveMonsterRelief)
