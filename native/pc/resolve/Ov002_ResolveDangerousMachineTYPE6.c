#include "game/ov002_duel.h"

struct Ov002Self;
struct Arg { unsigned short id; unsigned short side:1; unsigned short idx:5; unsigned short rest:10; };
struct State { char pad[0x5a8]; int mode; };
extern struct State data_ov002_022ce288;

extern void func_ov002_021ae400(int a,int b);
extern int Ov002_DestroySlot(void *, int, int);
extern int Ov002_DrawCards(int a, int b);
#include "links/slot_selection.h"
#include "effects/effects.h"
extern int Ov002_IsTargetPicked(void);
extern void func_ov002_0226ad5c(int a,int b,int c,int d);
extern void func_ov002_0226b258(int player, int slot);
int Ov002_ResolveDangerousMachineTYPE6(struct Arg *self) {
 switch(data_ov002_022ce288.mode) {
 case 0x80:
  func_ov002_0226b258(self->side,self->idx);
  return 0x7f;
 case 0x7f:
  switch(data_ov002_022cf16c.replyValues[0]) {
  case 1: func_ov002_0226ad5c(self->side,1,0,0); return 0;
  case 2: func_ov002_0226ad5c(1-self->side,1,0,1); return 0;
  case 3: Ov002_DrawCards(self->side,1); return 0;
  case 4: Ov002_DrawCards(1-self->side,1); return 0;
  case 5: return Ov002_CountSlotsWhere(self, fit_func_ov002_021e96a0) ? 0x7e : 0;
  case 6: Ov002_DestroySlot(self, self->side, self->idx); return 0;
  default: return 0;
  }
 case 0x7e:
  func_ov002_021ae400(self->side,0x62);
  Ov002_StartSlotSelection(self->side, self->id, fit_func_ov002_021e96a0);
  return 0x7d;
 case 0x7d:
  if (!Ov002_IsTargetPicked()) return 0x7e;
  Ov002_DestroySlot(self, data_ov002_022cf16c.selectedPlayer,
                              data_ov002_022cf16c.selectedArea + data_ov002_022cf16c.selectedIndex);
  return 0;
 default: return 0;
 }
}

#include "adapter.h"

GX_TRIGGER(Ov002_ResolveDangerousMachineTYPE6)
