#include "list_owner.h"
#include "effects/effects.h"
#include "links/trigger_actions.h"
#include "request/request.h"

extern int data_ov002_022cd744[];
extern void Ov002_QueueSetHandOpen(int player, int open);
extern void func_ov002_021ae400(int player, int message);
extern int func_ov002_0222ca78(int player, int area, int index);
extern void func_ov002_022592ec(int reference);
extern int Ov002_IsTargetPicked(void);

int Ov002_ResolveLightOfJudgment(PcTrigger *self) {
    switch (data_ov002_022ce288.result) {
    case 0x80:
        if (data_ov002_022cf16c.players[(1 - self->side) & 1].handCount == 0) {
            if (Ov002_CountFittingSlots(self) == 0) return 0;
        }
        Ov002_QueueSetHandOpen(1 - self->side, 1);
        return 0x7f;
    case 0x7f:
        if (data_ov002_022cd744[self->side] == 1) {
            Ov002_AiPickTarget(self->side, self->id, func_ov002_0222ca78);
        } else {
            func_ov002_021ae400(self->side, 0x3a);
            func_ov002_022592ec(pc_request_reference(func_ov002_0222ca78));
        }
        return 0x7e;
    case 0x7e:
        if (Ov002_IsTargetPicked() != 0) {
            if (data_ov002_022cf16c.selectedArea == 0xb) {
                Ov002_SendHandCardToGrave(1 - self->side,
                    &data_ov002_022cf16c.players[(1 - self->side) & 1].hand[data_ov002_022cf16c.selectedIndex], 1);
            } else {
                Ov002_SendSlotToGrave(self,
                                      data_ov002_022cf16c.selectedPlayer,
                                      data_ov002_022cf16c.selectedArea + data_ov002_022cf16c.selectedIndex);
            }
            Ov002_QueueSetHandOpen(1 - self->side, 0);
            return 0;
        }
        return 0x7f;
    default:
        return 0;
    }
}

#include "adapter.h"

GX_TRIGGER(Ov002_ResolveLightOfJudgment)
