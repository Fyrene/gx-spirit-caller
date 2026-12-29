typedef unsigned short u16;
struct Card {
 u16 id;
 u16 player:1;
 u16 row:5;
 u16 type:6;
 u16 pad:2;
 u16 other:1;
 u16 last:1;
};
extern int Ov002_GetEquippedSlot(int player, int idx);
extern int Ov002_SlotHasEffect(int arg0, int arg1, int arg2);
extern int Ov002_CanTribute(int a, int b, int c);
extern int Ov002_CountFreeMonsterZonesUncapped(int self);
extern int Ov002_IsZoneUsable(int a, int b);
extern int Ov002_CanSpecialSummon(int a);
extern int Ov002_GetCardListArgument(struct Card *self);
extern int Ov002_CountListableCards(int player, int arg1, int arg2);
extern char gOv002_Duel_DeckCount[];
int Ov002_CanActivateTributeEquippedForSummon(struct Card *self) {
 int slot;
 int side = self->player ^ self->other;
 int row;
 slot = Ov002_GetEquippedSlot(self->player, self->row);
 if (slot == 0xffff) return 0;
 if (!Ov002_SlotHasEffect(self->player, self->row, self->id)) return 0;
 row = (unsigned char)(slot >> 8);
 slot = (unsigned char)slot;
 if (!Ov002_CanTribute(side, slot, row)) return 0;
 if (!Ov002_CountFreeMonsterZonesUncapped(side)) {
  if (slot != side || !Ov002_IsZoneUsable(slot, row)) return 0;
 }
 if (!Ov002_CanSpecialSummon(side)) return 0;
 if (*(int *)(gOv002_Duel_DeckCount + (self->player & 1) * 0x868) == 0) {
  int value = Ov002_GetCardListArgument(self);
  if (!Ov002_CountListableCards(self->player, self->id, value)) return 0;
 }
 return 1;
}

#include "checks.h"

int check_Ov002_CanActivateTributeEquippedForSummon(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateTributeEquippedForSummon(card);
}
