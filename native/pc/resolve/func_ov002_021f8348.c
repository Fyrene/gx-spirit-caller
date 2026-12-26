#include "game/ov002_duel.h"

struct Hdr { u16 pad0; u16 side:1; u16 rest:15; };
struct Node { u16 id; u16 side:1; u16 slot:5; u16 category:6; u16 rest:4; u16 pad[4]; u16 count; };
struct State { char pad[0x5b4]; int step; };
extern struct State data_ov002_022ce288;

extern int func_ov002_021f4194(u16 *p);
#include "dialog_text.h"
#include "request/request.h"
#include "links/slot_selection.h"
extern PcFit func_ov002_021f82b8;
extern int Ov002_IsTargetPicked(void);
extern void func_ov002_021d91e0(int a, int b, int c);
int func_ov002_021f8348(struct Node *self) {
 char buf[256];
 if (self->category == 0x23) return 1;
 switch (data_ov002_022ce288.step) {
 case 0:
 pc_request_number(buf, DialogText_Get(0x11c), func_ov002_021f4194(&self->id));
 pc_request_text(self->side, buf);
 self->count = func_ov002_021f4194(&self->id);
 data_ov002_022ce288.step++;
 return 0;
 case 1:
 func_ov002_022593a8(self->side, self->id, func_ov002_021f82b8);
 data_ov002_022ce288.step++;
 return 0;
 case 2:
 if (Ov002_IsTargetPicked()) {
 func_ov002_021d91e0(data_ov002_022cf16c.selectedPlayer, data_ov002_022cf16c.selectedArea + data_ov002_022cf16c.selectedIndex, -1);
 self->count--;
 if (self->count == 0) return 1;
 }
 data_ov002_022ce288.step--;
 return 0;
 }
 return 0;
}

#include "adapter.h"
GX_TRIGGER(func_ov002_021f8348)
