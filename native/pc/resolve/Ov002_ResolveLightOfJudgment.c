#include "list_owner.h"
#include "effects/effects.h"
#include "links/trigger_actions.h"
#include "request/request.h"

extern int gOv002_PlayerTypes[];
extern void Ov002_QueueSetHandOpen(int player, int open);
extern void Ov002_ShowPrompt(int player, int message);
extern int Ov002_GetOpponentHandOrSlotAction(int player, int area, int index);
extern void Ov002_StartKind7LocalSelection(int reference);
extern int Ov002_IsTargetPicked(void);

int Ov002_ResolveLightOfJudgment(PcTrigger *self) {
    switch (gOv002_Chain.result) {
    case 0x80:
        if (gOv002_Duel.players[(1 - self->side) & 1].handCount == 0) {
            if (Ov002_CountFittingSlots(self) == 0) return 0;
        }
        Ov002_QueueSetHandOpen(1 - self->side, 1);
        return 0x7f;
    case 0x7f:
        if (gOv002_PlayerTypes[self->side] == 1) {
            Ov002_AiPickTarget(self->side, self->id, Ov002_GetOpponentHandOrSlotAction);
        } else {
            Ov002_ShowPrompt(self->side, 0x3a);
            Ov002_StartKind7LocalSelection(pc_request_reference(Ov002_GetOpponentHandOrSlotAction));
        }
        return 0x7e;
    case 0x7e:
        if (Ov002_IsTargetPicked() != 0) {
            if (gOv002_Duel.selectedArea == 0xb) {
                Ov002_SendHandCardToGrave(1 - self->side,
                    &gOv002_Duel.players[(1 - self->side) & 1].hand[gOv002_Duel.selectedIndex], 1);
            } else {
                Ov002_SendSlotToGrave(self,
                                      gOv002_Duel.selectedPlayer,
                                      gOv002_Duel.selectedArea + gOv002_Duel.selectedIndex);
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
