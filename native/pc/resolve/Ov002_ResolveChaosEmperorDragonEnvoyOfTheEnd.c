#include "game/ov002_duel.h"

typedef struct Card {
 u16 id; u16 side:1; u16 unused2:13; u16 flipped:1; u16 unused3:1;
 u16 unused4:5; u16 active:1; u16 unused5:10;
 u16 pad[9]; u16 effect; u16 owner:1; u16 unused6:15;
} Card;
struct State { char pad[0x5a8]; int phase; int count; };
extern struct State gOv002_Chain;

extern int Ov002_CanSlotGoToGrave(int player, int index);
extern void Ov002_SendHandCardToGrave(int, void *, int);
extern int Ov002_SendSlotsToGrave(void *a, int b);
extern int Ov002_DealEffectDamage(Card *card, int side, int amount);
int Ov002_ResolveChaosEmperorDragonEnvoyOfTheEnd(Card *self) {
 int player, i;
 switch (gOv002_Chain.phase) {
 case 0x80:
  gOv002_Chain.count=0;
  for(player=0; player<2; player++) {
   for(i=0; i<=10; i++) {
    if(Ov002_CanSlotGoToGrave(player,i)) gOv002_Chain.count++;
   }
  }
  Ov002_SendSlotsToGrave(self,-1);
  return 0x7f;
 case 0x7f:
  player=self->side;
  if(gOv002_Duel.players[player & 1].handCount==0) return 0x7e;
  Ov002_SendHandCardToGrave(player,gOv002_Duel.players[player & 1].hand,0);
  gOv002_Chain.count++;
  return 0x7f;
 case 0x7e:
  player=1-self->side;
  if(gOv002_Duel.players[player & 1].handCount==0) return 0x7d;
  Ov002_SendHandCardToGrave(player,gOv002_Duel.players[player & 1].hand,0);
  gOv002_Chain.count++;
  return 0x7e;
 case 0x7d:
  Ov002_DealEffectDamage(self,1-self->side,gOv002_Chain.count*0x12c);
  return 0;
 }
 return 0;
}

#include "adapter.h"

GX_TRIGGER(Ov002_ResolveChaosEmperorDragonEnvoyOfTheEnd)
