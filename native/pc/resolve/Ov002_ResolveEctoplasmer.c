#include "game/ov002_duel.h"

typedef struct { u16 f0; u16 flag0:1; u16 field:5; u16 :10; } Card021c1e44;
typedef struct Card {
 u16 id; u16 side:1; u16 unused2:13; u16 flipped:1; u16 unused3:1;
 u16 unused4:5; u16 active:1; u16 unused5:10; u16 pad[9];
 u16 effect; u16 owner:1; u16 unused6:15;
} Card;
extern char gOv002_Chain[];

extern int Card_GetAttack(int unused0);
extern int Ov002_IsSlotUnaffectedByEffect(Card021c1e44 *a0, int a1, int a2);
extern int Ov002_TributeSlot(Card *self, int b, int c);
extern int Ov002_DealEffectDamage(Card *card, int side, int amount);
extern int Ov002_CountFittingSlots(void *self);
extern void Ov002_RequestChooseEffectTarget(int arg0, int arg1, int arg2);
int Ov002_ResolveEctoplasmer(Card *self) {
 int player, slot, amount;
 int pair;
 switch (*(int *)(gOv002_Chain + 0x5a8)) {
 case 0x80:
  if (Ov002_CountFittingSlots(self) == 0) return 0;
  Ov002_RequestChooseEffectTarget(gOv002_Duel.turnPlayer, self->id, self->side);
  return 0x7f;
 case 0x7f:
  pair = gOv002_Duel.replyValues[0];
  player = (u8)pair;
  slot = (u8)(pair >> 8);
  amount = Card_GetAttack(gOv002_Duel.players[player & 1].slots[slot].card.id);
  if (Ov002_IsSlotUnaffectedByEffect((Card021c1e44 *)self, player, slot) != 0) return 0;
  Ov002_TributeSlot(self, player, slot);
  Ov002_DealEffectDamage(self, 1 - gOv002_Duel.turnPlayer, (amount + 1) >> 1);
  return 0;
 }
 return 0;
}

#include "adapter.h"

GX_TRIGGER(Ov002_ResolveEctoplasmer)
