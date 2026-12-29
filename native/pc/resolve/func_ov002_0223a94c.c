#include "game/ov002_duel.h"

typedef struct { u16 f_0; u16 f_2; } Self02210104;
struct Self { u16 f0; u16 side:1; u16 idx:5; u16 rest:10; u16 pad:6; u16 value:9; u16 pad2:1; };
struct Global { char pad[0x484]; int count; char pad2[0x120]; int state; };
extern struct Global gOv002_Chain;

extern int Ov002_ReturnSlotToHand(void *a, int b, int c);
extern int Ov002_ReturnSlotToDeck(void *a, int b, int c);
extern void Ov002_QueueDeckShuffle(int arg0);
extern void Ov002_BeginEventGroupKeepingEvents(void);
extern void Ov002_EndEventGroup(void);
extern int Ov002_ResolveLifePointChanges(Self02210104 *self, int unused1);
int Ov002_ResolveChangeLifeAndRecycleByChain(struct Self *self, int unused1) {
 switch (gOv002_Chain.state) {
 case 0x80:
  Ov002_ResolveLifePointChanges((Self02210104 *)self, unused1);
  return 0x7f;
 case 0x7f: {
  Ov002CardWord *slot = &gOv002_Duel.players[self->side & 1].slots[self->idx].card;
  if (self->value != slot->index * 2 + slot->player) return 0;
  if (gOv002_Chain.count == 0) return 0;
  Ov002_BeginEventGroupKeepingEvents();
  if (gOv002_Chain.count + 1 >= 4) {
   Ov002_ReturnSlotToHand(self, self->side, self->idx);
  } else {
   Ov002_ReturnSlotToDeck(self, self->side, self->idx);
   Ov002_QueueDeckShuffle(self->value & 1);
  }
  Ov002_EndEventGroup();
  return 0;
 }
 }
 return 0;
}

#include "adapter.h"

GX_CONTEXT_FLAG(Ov002_ResolveChangeLifeAndRecycleByChain)
