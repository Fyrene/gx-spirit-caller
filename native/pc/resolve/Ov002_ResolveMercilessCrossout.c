#include "links/trigger_actions.h"
#include "effects/effects.h"
#include "list_owner.h"

extern void func_ov002_0226af58(int arg0, int arg1, int arg2);
int Ov002_ResolveMercilessCrossout(PcTrigger *self) {
 int ret, x, y;
 int side;
 switch (data_ov002_022ce288.result) {
 case 0x80:
  if (Ov002_IsTargetStillThere(self, 0, &ret)) {
   x = (u8)ret;
   y = (u8)((u16)ret >> 8);
   if (func_ov002_0225764c(self, x, y)) {
    Ov002_SendSlotToGrave(self, x, y);
    return 0x7f;
   }
  }
  return 0;
 case 0x7f:
  side = 1 - self->side;
  if (data_ov002_022cf16c.players[side].handCount)
   func_ov002_0226af58(side, 1, 1);
  return 0;
 }
 return 0;
}

#include "adapter.h"

GX_TRIGGER(Ov002_ResolveMercilessCrossout)
