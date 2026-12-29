#include "game/ov002_duel.h"

struct node { char _pad[8]; u16 arr8[5]; u16 f18; };
struct Self {
 u16 id;
 u16 side:1; u16 index:5; u16 rest2:10;
 u16 rest4:6; u16 value:9; u16 pad4:1;
 u16 f6; u16 f8; u16 fa; u16 state;
};

extern int Ov002_IsTargetStillThere(struct node *, int, int *);
extern u16 Ov002_GetTargetSlot(struct node *arg0, int arg1);
extern int Ov002_EffectStillFitsSlot(void *arg0, int arg1, int arg2);
extern int Ov002_CanEffectDestroySlot(struct Self *, int, int, int);
extern int Ov002_RemoveSlotFromPlay(void *a, int b, int c, int unused3);
extern void Ov002_QueueSetSlotCounter(int flag, int arg1, int arg2);
int Ov002_ResolveTheWingedDragonOfRa(struct Self *self) {
 switch (self->state) {
 case 1:
  if (Ov002_IsTargetStillThere((struct node *)self, 0, 0)) {
   int packed = (u16)Ov002_GetTargetSlot((struct node *)self, 0);
   int side = packed & 0xff;
   int index = ((u16)packed >> 8) & 0xff;
   if (Ov002_EffectStillFitsSlot(self, side, index)) {
    if (Ov002_CanEffectDestroySlot(self, side, index, 1)) {
     Ov002_RemoveSlotFromPlay(self, side, index, 2);
    }
   }
  }
  return 0;
 case 2:
  {
   Ov002CardWord *slot = &gOv002_Duel.players[self->side & 1].slots[self->index].card;
   if (self->value != slot->player + (slot->index << 1)) return 0;
   if (gOv002_Duel.players[self->side & 1].slots[self->index].active == 0) return 0;
   Ov002_QueueSetSlotCounter(self->side, self->index, self->f8);
  }
  return 0;
 }
 return 0;
}

#include "adapter.h"

GX_TRIGGER(Ov002_ResolveTheWingedDragonOfRa)
