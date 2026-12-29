#include "game/ov002_duel.h"

struct Hdr { u16 pad0; u16 side:1; u16 rest:15; };
struct Node { u16 id; u16 side:1; u16 slot:5; u16 category:6; u16 rest:4; u16 pad[4]; u16 count; };
struct State { char pad[0x5b4]; int step; };
extern struct State gOv002_Chain;

extern int Ov002_GetSpellCounterCost(u16 *p);
#include "dialog_text.h"
#include "request/request.h"
#include "links/slot_selection.h"
extern PcFit Ov002_IsOwnSpellCounterSource;
extern int Ov002_IsTargetPicked(void);
extern void Ov002_QueueChangeCappedCounters(int a, int b, int c);
int Ov002_StartChooseSpellCountersToSpend(struct Node *self) {
 char buf[256];
 if (self->category == 0x23) return 1;
 switch (gOv002_Chain.step) {
 case 0:
 pc_request_number(buf, DialogText_Get(0x11c), Ov002_GetSpellCounterCost(&self->id));
 pc_request_text(self->side, buf);
 self->count = Ov002_GetSpellCounterCost(&self->id);
 gOv002_Chain.step++;
 return 0;
 case 1:
 Ov002_StartKind10SlotSelection(self->side, self->id, Ov002_IsOwnSpellCounterSource);
 gOv002_Chain.step++;
 return 0;
 case 2:
 if (Ov002_IsTargetPicked()) {
 Ov002_QueueChangeCappedCounters(gOv002_Duel.selectedPlayer, gOv002_Duel.selectedArea + gOv002_Duel.selectedIndex, -1);
 self->count--;
 if (self->count == 0) return 1;
 }
 gOv002_Chain.step--;
 return 0;
 }
 return 0;
}

#include "adapter.h"
GX_TRIGGER(Ov002_StartChooseSpellCountersToSpend)
