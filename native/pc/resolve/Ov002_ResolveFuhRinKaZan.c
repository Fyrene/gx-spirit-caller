#include "game/ov002_duel.h"

struct Ov002Self { u16 a; u16 b0:1; u16 pad:15; };
struct State { char pad[0x5a8]; int state; int choice; };
extern struct State gOv002_Chain;

extern int gOv002_PlayerTypes[];
#include "fits/fits.h"
extern int Ov002_CountSlotsWhere(void *self, PcFit *fn);
extern int Ov002_DrawCards(int a, int b);
extern u32 Ov002_GetSlotMaskWhere(void *ctx, int (*cb)(void *, int, int));
extern int Ov002_CountActiveCardsOf(int player, int id, int except);
extern int Ov002_DestroySlots(void *a, int b);
extern void Ov002_RequestRandomDiscard(int arg0, int arg1, int arg2);
extern void Ov002_RequestShowSelection(int arg0, int arg1, int arg2);
extern int Ov002_GetEffectOptionMessage(int id, int index);
extern int Ov002_AskFromFourOptions(int id, int a, int b, int c, int d, int mask);
int Ov002_ResolveFuhRinKaZan(struct Ov002Self *self) {
 int mask, side, i;
 int a,b,c,d;
 switch (gOv002_Chain.state) {
 case 0x80:
  mask=0;
  if (Ov002_CountSlotsWhere(self, fit_func_ov002_021e96a0)) mask |= 1;
  if (Ov002_CountSlotsWhere(self, fit_func_ov002_021eb8c8)) mask |= 2;
  side=self->b0;
  if (gOv002_Duel.players[(1-side)&1].handCount) mask |= 4;
  if (gOv002_Duel.players[side&1].deckCount >= 2) {
   if (gOv002_Duel.phase == 0 || Ov002_CountActiveCardsOf(1-side,0x178b,-1)==0) mask |= 8;
  }
  if (!mask) return 0;
  if (gOv002_PlayerTypes[self->b0] == 1) {
   for(i=0;i<4;i++) if (mask & (1<<i)) break;
   gOv002_Duel.dialogResult=i;
  } else {
   a=Ov002_GetEffectOptionMessage(self->a,0);
   b=Ov002_GetEffectOptionMessage(self->a,1);
   c=Ov002_GetEffectOptionMessage(self->a,2);
   d=Ov002_GetEffectOptionMessage(self->a,3);
   Ov002_AskFromFourOptions(0x103,a,b,c,d,mask);
  }
  return 0x7f;
 case 0x7f:
  gOv002_Chain.choice=gOv002_Duel.dialogResult;
  Ov002_RequestShowSelection(1-self->b0,self->a,gOv002_Duel.dialogResult);
  return 0x7e;
 case 0x7e:
  switch(gOv002_Chain.choice) {
  case 0: Ov002_DestroySlots(self, Ov002_GetSlotMaskWhere(self, fit_func_ov002_021e96a0)); break;
  case 1: Ov002_DestroySlots(self, Ov002_GetSlotMaskWhere(self, fit_func_ov002_021eb8c8)); break;
  case 2: Ov002_RequestRandomDiscard(1-self->b0,1,2); break;
  case 3: Ov002_DrawCards(self->b0,2); break;
  }
  return 0;
 }
 return 0;
}

#include "adapter.h"

GX_TRIGGER(Ov002_ResolveFuhRinKaZan)
