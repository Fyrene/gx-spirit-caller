#include "game/ov002_duel.h"

typedef struct { unsigned short f0; unsigned short f2; } Self;
typedef struct { char pad[0x5b8]; int state; } State;
extern State gOv002_Chain;

extern int Ov002_CountFittingSlots(void *self);
#include "dialog_text.h"
#include "request/request.h"
#include "links/slot_selection.h"
extern int Ov002_FitsUnchosenSlot(void *arg0, int arg1, int arg2);
extern int Ov002_IsTargetPicked(void);
extern void Ov002_AddTarget(Self *self, int a, int b);
int Ov002_ChooseDistinctModeTenSlots(Self *self) {
    char buf[0x100];
    switch (gOv002_Chain.state) {
    case 0:
        if (Ov002_CountFittingSlots(self) < 2) return 1;
        pc_request_number(buf, DialogText_Get(0xa1), 2);
        pc_request_text(self->f2 & 1u, buf);
        /* fall through */
    case 2:
        Ov002_StartKind10SlotSelection(self->f2 & 1u, self->f0, Ov002_FitsUnchosenSlot);
        gOv002_Chain.state++;
        return 0;
    case 1:
    case 3:
        if (Ov002_IsTargetPicked() != 0) {
            Ov002_AddTarget(self, gOv002_Duel.selectedPlayer, gOv002_Duel.selectedArea + gOv002_Duel.selectedIndex);
            gOv002_Chain.state++;
            return 0;
        } else {
            gOv002_Chain.state--;
            return 0;
        }
    default: return 1;
    }
}

#include "adapter.h"
GX_TRIGGER(Ov002_ChooseDistinctModeTenSlots)
