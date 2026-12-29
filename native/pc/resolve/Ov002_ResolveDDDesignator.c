#include "game/ov002_duel.h"

struct Self { u16 id; u16 player:1; u16 rest:15; u16 pad[2]; u16 card; };
extern char gOv002_Chain[];

extern int Ov002_RunCanActivateTest(void *, void *);
extern void Ov002_QueueSetHandOpen(int self_thing, int arg1);
extern void Ov002_QueueWait(int arg0);
extern int Ov002_CountInHand(int arg0, int arg1);
extern int Card_HasSameName(int id, int arg);
extern void Ov002_RequestDDDesignatorHandChoice(int arg0, int arg1, int arg2);
extern void Ov002_QueueRemoveFromPlayByHandCopy(int a, Ov002CardWord *b, int c);
extern void Ov002_ShowPrompt(int a, int b);
extern void Ov002_RequestRandomHandChoice(int arg0, int arg1);
int Ov002_ResolveDDDesignator(struct Self *self, void *arg1) {
 u32 i;
 int card = self->card;
 switch (*(int *)(gOv002_Chain + 0x5a8)) {
 case 0x80: {
  int n;
  if (Ov002_RunCanActivateTest(self, arg1) == 0) return 0;
  Ov002_QueueSetHandOpen(1-self->player, 1);
  Ov002_QueueWait(0x1e);
  n = Ov002_CountInHand(1-self->player, (u16)card);
  if (n == 0) return 0x78;
  if (n == 1) {
   i = 0;
   if (i < gOv002_Duel.players[(1-self->player)&1].handCount) {
    do {
     if (Card_HasSameName(gOv002_Duel.players[(1-self->player)&1].hand[i].id, card) != 0)
      gOv002_Duel.replyValues[0] = i;
     i++;
    } while (i < gOv002_Duel.players[(1-self->player)&1].handCount);
   }
   return 0x7e;
  }
  return 0x7f;
 }
 case 0x7f:
  Ov002_RequestDDDesignatorHandChoice(1-self->player, self->id, card);
  return 0x7e;
 case 0x7e:
  Ov002_QueueRemoveFromPlayByHandCopy(1-self->player, &gOv002_Duel.players[(1-self->player)&1].hand[gOv002_Duel.replyValues[0]], 1);
  return 0x64;
 case 0x78:
  Ov002_ShowPrompt(self->player, 0x11);
  return 0x77;
 case 0x77:
  Ov002_RequestRandomHandChoice(self->player, 1);
  return 0x64;
 case 0x64:
  Ov002_QueueSetHandOpen(1-self->player, 0);
  return 0;
 }
 return 0;
}

#include "adapter.h"

GX_RECORDS(Ov002_ResolveDDDesignator, 0)
