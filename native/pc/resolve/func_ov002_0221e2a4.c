#include "game/ov002_duel.h"

struct Self { u16 id; u16 player:1; u16 rest:15; u16 pad[2]; u16 masks[2]; u16 count; };
struct State { char pad[0x5a8]; int mode; int remaining; };
extern struct State gOv002_Chain;

extern int Ov002_GetFittingSlots(void *self);
extern unsigned Ov002_DestroySlots(void *, unsigned);
extern void Ov002_AddPlayerEffect(int self, int a, int b, int c);
extern int Ov002_CountFittingSlots(void *self);
#include "dialog_text.h"
extern void pc_request_number(char out[256], const char *, int);
extern void pc_request_text(int, const char *);
extern int Ov002_EffectFitsUnmarkedSlot(void *arg0, int arg1, int arg2);
extern int Ov002_CountSlotsWhere(void *self, int (*fn)());
#include "links/slot_selection.h"
extern int Ov002_IsTargetPicked(void);
extern void Ov002_QueueShowTargetSlot(int arg0, int arg1);
int Ov002_ResolveDestroyAgainByGraveIncrease(struct Self *self) {
 char buf[256];
 switch (gOv002_Chain.mode) {
 case 0x80:
  gOv002_Chain.remaining = gOv002_Duel.players[0].graveCount + gOv002_Duel.players[1].graveCount;
  Ov002_DestroySlots(self, Ov002_GetFittingSlots(self));
  Ov002_AddPlayerEffect(self->player, self->id, 1, 0);
  return 0x7f;
 case 0x7f:
  { int a = gOv002_Duel.players[0].graveCount; int b = gOv002_Duel.players[1].graveCount; gOv002_Chain.remaining = (a + b) - gOv002_Chain.remaining; }
  self->masks[0] = self->masks[1] = 0;
  self->count = 1;
  if (gOv002_Chain.remaining <= 0) return 0;
  if (Ov002_CountFittingSlots(self) == 0) return 0;
  pc_request_number(buf, DialogText_Get(0x119), gOv002_Chain.remaining);
  pc_request_text(self->player, buf);
  return 0x7e;
 case 0x7e:
  if (Ov002_CountSlotsWhere(self, Ov002_EffectFitsUnmarkedSlot) == 0) return 0x7c;
  Ov002_StartSlotSelection(self->player, self->id, Ov002_EffectFitsUnmarkedSlot);
  return 0x7d;
 case 0x7d:
  if (Ov002_IsTargetPicked()) {
   int player = gOv002_Duel.selectedPlayer;
   int shift = gOv002_Duel.selectedArea + gOv002_Duel.selectedIndex;
   self->masks[player] |= 1 << shift;
   Ov002_QueueShowTargetSlot(player, shift);
   if (--gOv002_Chain.remaining) return 0x7e;
   return 0x7c;
  }
  return 0x7e;
 case 0x7c:
  Ov002_DestroySlots(self, self->masks[0] | (self->masks[1] << 16));
  return 0;
 }
 return 0;
}

#include "adapter.h"

GX_TRIGGER(Ov002_ResolveDestroyAgainByGraveIncrease)
