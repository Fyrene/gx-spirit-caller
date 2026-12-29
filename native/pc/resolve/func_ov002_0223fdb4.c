#include "game/ov002_duel.h"

struct Self { u16 id; u16 side:1; u16 slot:5; u16 rest:10; u16 f4; union {u16 raw; struct {u16 low:8; u16 high:8;} b;} f6; };
struct State { char pad[0x5b8]; int step; };
extern struct State gOv002_Chain;

extern int Ov002_FitsUnchosenSlot(void *arg0,int arg1,int arg2);
extern int Ov002_CountFittingSlots(void *self);
#include "dialog_text.h"
#include "request/request.h"
#include "links/slot_selection.h"
extern void Ov002_AddTarget(struct Self *self,int side,int slot);
extern int Ov002_IsTargetPicked(void);
#include "resolve/adapter.h"
int Ov002_ChooseDistinctFieldTargets(struct Self *self) {
    char buf[256];
    int count=2;
    if(self->id==0x18f8) count=gOv002_Duel.players[self->side & 1].slots[self->slot].counter;
    switch(gOv002_Chain.step) {
    case 0:
        if(Ov002_CountFittingSlots(self)<count) return 1;
        gOv002_Chain.step++;
        return 0;
    case 1:
        switch(self->id) {
        case 0x1147: pc_request_text(self->side, DialogText_Get(0x69)); break;
        case 0x11f0: case 0x18f8:
            pc_request_number(buf, DialogText_Get(0x71), count);
            pc_request_text(self->side, buf);
            break;
        case 0x184a:
            pc_request_number(buf, DialogText_Get(0x116), count);
            pc_request_text(self->side, buf);
            break;
        case 0x17ea:
            pc_request_number(buf, DialogText_Get(0x6d), count);
            pc_request_text(self->side, buf);
            break;
        case 0x1a35: pc_request_text(self->side, DialogText_Get(0x119)); break;
        default: pc_bad_effect_id(__func__, self->id);
        }
        Ov002_StartSlotSelection(self->side,self->id,Ov002_FitsUnchosenSlot);
        gOv002_Chain.step++;
        return 0;
    case 3:
        Ov002_StartKind10SlotSelection(self->side,self->id,Ov002_FitsUnchosenSlot);
        gOv002_Chain.step++;
        return 0;
    case 2: case 4:
        if(Ov002_IsTargetPicked()) {
            Ov002_AddTarget(self,gOv002_Duel.selectedPlayer,gOv002_Duel.selectedArea+gOv002_Duel.selectedIndex);
            if(count<=self->f6.b.low) return 1;
            gOv002_Chain.step=3;
            return 0;
        }
        gOv002_Chain.step--;
        return 0;
    }
    return 1;
}

#include "adapter.h"
GX_TRIGGER(Ov002_ChooseDistinctFieldTargets)
