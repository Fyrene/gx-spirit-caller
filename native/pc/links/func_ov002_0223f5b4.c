#include "game/ov002_duel.h"

#include "slot_selection.h"
#include "effects/effects.h"
#include "trigger_actions.h"
#include "list_owner.h"
extern int Ov002_IsTargetPicked(void);
int Ov002_ChoosePlayerFieldTarget(PcTrigger *self, PcTrigger *arg1) {
    switch (gOv002_Chain.second_result) {
    case 0:
        if (Ov002_CountFittingSlots(self) == 0) return 1;
        Ov002_ShowFieldTargetPrompt(self, arg1);
        Ov002_StartSlotSelection(self->side, self->id, Ov002_EffectFitsSlot);
        gOv002_Chain.second_result++;
        return 0;
    case 1:
        if (Ov002_IsTargetPicked() != 0) {
            Ov002_AddTarget(self, gOv002_Duel.selectedPlayer, gOv002_Duel.selectedArea + gOv002_Duel.selectedIndex);
            return 1;
        }
        gOv002_Chain.second_result--;
        return 0;
    }
    return 1;
}
