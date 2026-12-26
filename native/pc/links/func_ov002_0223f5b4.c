#include "game/ov002_duel.h"

#include "slot_selection.h"
#include "effects/effects.h"
#include "trigger_actions.h"
#include "list_owner.h"
extern int Ov002_IsTargetPicked(void);
int func_ov002_0223f5b4(PcTrigger *self, PcTrigger *arg1) {
    switch (data_ov002_022ce288.second_result) {
    case 0:
        if (Ov002_CountFittingSlots(self) == 0) return 1;
        func_ov002_0223e21c(self, arg1);
        Ov002_StartSlotSelection(self->side, self->id, Ov002_EffectFitsSlot);
        data_ov002_022ce288.second_result++;
        return 0;
    case 1:
        if (Ov002_IsTargetPicked() != 0) {
            Ov002_AddTarget(self, data_ov002_022cf16c.selectedPlayer, data_ov002_022cf16c.selectedArea + data_ov002_022cf16c.selectedIndex);
            return 1;
        }
        data_ov002_022ce288.second_result--;
        return 0;
    }
    return 1;
}
