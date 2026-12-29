#include "links/trigger_actions.h"
#include "effects/effects.h"
#include "list_owner.h"

extern void Ov002_RequestMercilessCrossoutHandSend(int arg0, int arg1, int arg2);
int Ov002_ResolveMercilessCrossout(PcTrigger *self) {
 int ret, x, y;
 int side;
 switch (gOv002_Chain.result) {
 case 0x80:
  if (Ov002_IsTargetStillThere(self, 0, &ret)) {
   x = (u8)ret;
   y = (u8)((u16)ret >> 8);
   if (Ov002_EffectStillFitsSlot(self, x, y)) {
    Ov002_SendSlotToGrave(self, x, y);
    return 0x7f;
   }
  }
  return 0;
 case 0x7f:
  side = 1 - self->side;
  if (gOv002_Duel.players[side].handCount)
   Ov002_RequestMercilessCrossoutHandSend(side, 1, 1);
  return 0;
 }
 return 0;
}

#include "adapter.h"

GX_TRIGGER(Ov002_ResolveMercilessCrossout)
