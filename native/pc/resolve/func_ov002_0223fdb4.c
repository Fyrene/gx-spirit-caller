#include "game/ov002_duel.h"

struct Self { u16 id; u16 side:1; u16 slot:5; u16 rest:10; u16 f4; union {u16 raw; struct {u16 low:8; u16 high:8;} b;} f6; };
struct State { char pad[0x5b8]; int step; };
extern struct State data_ov002_022ce288;

extern int func_ov002_0223fd74(void *arg0,int arg1,int arg2);
extern int Ov002_CountFittingSlots(void *self);
#include "dialog_text.h"
#include "request/request.h"
#include "links/slot_selection.h"
extern void Ov002_AddTarget(struct Self *self,int side,int slot);
extern int Ov002_IsTargetPicked(void);
#include "resolve/adapter.h"
int func_ov002_0223fdb4(struct Self *self) {
    char buf[256];
    int count=2;
    if(self->id==0x18f8) count=data_ov002_022cf16c.players[self->side & 1].slots[self->slot].counter;
    switch(data_ov002_022ce288.step) {
    case 0:
        if(Ov002_CountFittingSlots(self)<count) return 1;
        data_ov002_022ce288.step++;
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
        Ov002_StartSlotSelection(self->side,self->id,func_ov002_0223fd74);
        data_ov002_022ce288.step++;
        return 0;
    case 3:
        func_ov002_022593a8(self->side,self->id,func_ov002_0223fd74);
        data_ov002_022ce288.step++;
        return 0;
    case 2: case 4:
        if(Ov002_IsTargetPicked()) {
            Ov002_AddTarget(self,data_ov002_022cf16c.selectedPlayer,data_ov002_022cf16c.selectedArea+data_ov002_022cf16c.selectedIndex);
            if(count<=self->f6.b.low) return 1;
            data_ov002_022ce288.step=3;
            return 0;
        }
        data_ov002_022ce288.step--;
        return 0;
    }
    return 1;
}

#include "adapter.h"
GX_TRIGGER(func_ov002_0223fdb4)
