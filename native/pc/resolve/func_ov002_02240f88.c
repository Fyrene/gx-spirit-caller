#include "game/ov002_duel.h"

#include "list_owner.h"
#include "dialog_text.h"
#include "duel_card_tables.h"
#include "request/request.h"
#include "prompt_text.h"
#include "resolve/adapter.h"
#include "links/slot_selection.h"
_Static_assert(offsetof(LegacyEvents, second_result) == 0x5b8, "EUR target phase");
extern void Ov002_AddTarget(PcTrigger *self, int side, int slot);
extern PcFit Ov002_FitsAlternateMonsterTarget, Ov002_FitsSameSideAlternateMonster, Ov002_FitsAlternateSpellOrTrap;
extern int Ov002_IsTargetPicked(void);
int Ov002_ChooseReplacementEffectTarget(PcTrigger *self, PcTrigger *arg) {
    PcFit *callback;
    char buffer[256];
    switch (self->id) {
    case 0x1327: callback = Ov002_FitsAlternateMonsterTarget; break;
    case 0x140a: callback = Ov002_FitsSameSideAlternateMonster; break;
    case 0x1719: callback = Ov002_FitsAlternateSpellOrTrap; break;
    default: pc_bad_effect_id(__func__, self->id);
    }
    switch (gOv002_Chain.second_result) {
    case 0:
        pc_expand_text(buffer, DialogText_Get(0x8a), "%s", Card_GetName(arg->id));
        pc_request_text(self->side, buffer);
        pc_swap_list_owner(arg);
        Ov002_StartSlotSelection(self->side, self->id, callback);
        gOv002_Chain.second_result++;
        return 0;
    case 1:
        if (Ov002_IsTargetPicked()) {
            Ov002_AddTarget(self, gOv002_Duel.selectedPlayer, gOv002_Duel.selectedArea + gOv002_Duel.selectedIndex);
            gOv002_Chain.second_result++;
            return 0;
        } else {
            gOv002_Chain.second_result--;
            return 0;
        }
    case 2:
        pc_swap_list_owner(self);
        return 1;
    }
    return 0;
}

#include "adapter.h"
GX_RECORDS(Ov002_ChooseReplacementEffectTarget, 1)
