#include "game/ov002_duel.h"

struct Obj {
 u16 first;
 u16 side:1; u16 slot:5; u16 unused2:10;
 u16 bit0:1; u16 bit1:1; u16 bit2:1; u16 bit3:1; u16 pad4:2; u16 key:9; u16 pad5:1;
};
extern unsigned int Ov002_FindCard(int key);
extern void Ov002_DisableSlotCopyAndShowNegation(int player, int idx, int value);
extern int Ov002_DestroySlot(void *arg0, int arg1, int arg2);
extern int Ov002_QueueDestroyCardInBattleBuffer(void *self, int flag);
extern void Ov002_DestroyDeckCard(int a, int b, int c);
extern void Ov002_QueueDeckShuffle(int arg0);
extern int gOv002_Battle[];

int Ov002_ResolveNegateAndDestroyAcrossAreas(struct Obj *self, struct Obj *other) {
 unsigned int packed;
 int kind;
 if (!other) return 0;
 other->bit1 = 1;
 other->bit2 = other->bit1;
 other->bit3 = other->bit2;
 packed = Ov002_FindCard(other->key);
 Ov002_DisableSlotCopyAndShowNegation(other->side, other->slot, other->key);
 kind = ((u16)packed >> 8) & 0xff;
 if ((unsigned int)kind <= 10) {
  if ((u16)(packed >> 16)) {
   Ov002_QueueDestroyCardInBattleBuffer(self, gOv002_Battle[1] == other->side && gOv002_Battle[8] == other->slot);
  } else {
   Ov002_DestroySlot(self, other->side, other->slot);
  }
 } else if (kind == 11) {
  int side = other->side;
  int index = (u16)(packed >> 16);
  Ov002Player *row = &gOv002_Duel.players[side & 1];
  Ov002_DestroyHandCard(side, (u16)index, &row->hand[(u16)index], side != self->side);
 } else if (kind == 13) {
  int side = packed & 0xff;
  Ov002_DestroyDeckCard(side, (u16)(packed >> 16), side != self->side);
  Ov002_QueueDeckShuffle(side);
 }
 return 0;
}

#include "adapter.h"

GX_RECORDS(Ov002_ResolveNegateAndDestroyAcrossAreas, 0)
