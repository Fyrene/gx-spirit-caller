#include "game/ov002_duel.h"

struct Obj {
 u16 id;
 u16 side:1; u16 rest2:15;
 u16 pad4:2; u16 disabled:1; u16 rest4:13;
};
struct Slot { u32 id:13; u32 rest:19; char pad[4]; u16 active; char tail[10]; };
extern char data_ov002_022ce288[];

extern char *Card_GetAttributeName(int idx);
extern void pc_request_name(int, const char *);
extern int Ov002_SlotHasAttribute(int a, int b, int bit);
extern unsigned Ov002_DestroySlots(void *, unsigned);
extern void func_ov002_0226b0f0(int arg0, int arg1, int arg2, int arg3);
int Ov002_ResolveEarthshaker(struct Obj *self) {
 int i, j, side, bit, mask;
 if (self->disabled) return 0;
 switch (*(int *)(data_ov002_022ce288 + 0x5a8)) {
 case 0x80:
  func_ov002_0226b0f0(self->side, self->id, 2, 0xff);
  return 0x7f;
 case 0x7f:
  func_ov002_0226b0f0(1-self->side, self->id, 1, data_ov002_022cf16c.replyValues[0]);
  return 0x7e;
 case 0x7e:
  pc_request_name(self->side, Card_GetAttributeName(data_ov002_022cf16c.replyValues[1]));
  return 0x7d;
 case 0x7d:
  bit = data_ov002_022cf16c.replyValues[1];
  mask = 0;
  for (i=0;i<2;i++) {
   if (i) side=self->side; else side=1-self->side;
   for (j=0;j<5;j++) {

    if (data_ov002_022cf16c.players[side&1].slots[j].card.id && data_ov002_022cf16c.players[side&1].slots[j].active) {
     if (Ov002_SlotHasAttribute(side,j,bit)) mask |= 1 << (side*16+j);
    }
   }
  }
  Ov002_DestroySlots(self, mask);
  return 0;
 }
 return 0;
}

#include "adapter.h"

GX_TRIGGER(Ov002_ResolveEarthshaker)
