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
extern PcFit func_ov002_02240ee4, func_ov002_02240efc, func_ov002_02240f44;
extern int Ov002_IsTargetPicked(void);
int func_ov002_02240f88(PcTrigger *self, PcTrigger *arg) {
    PcFit *callback;
    char buffer[256];
    switch (self->id) {
    case 0x1327: callback = func_ov002_02240ee4; break;
    case 0x140a: callback = func_ov002_02240efc; break;
    case 0x1719: callback = func_ov002_02240f44; break;
    default: pc_bad_effect_id(__func__, self->id);
    }
    switch (data_ov002_022ce288.second_result) {
    case 0:
        pc_expand_text(buffer, DialogText_Get(0x8a), "%s", Card_GetName(arg->id));
        pc_request_text(self->side, buffer);
        pc_swap_list_owner(arg);
        Ov002_StartSlotSelection(self->side, self->id, callback);
        data_ov002_022ce288.second_result++;
        return 0;
    case 1:
        if (Ov002_IsTargetPicked()) {
            Ov002_AddTarget(self, data_ov002_022cf16c.selectedPlayer, data_ov002_022cf16c.selectedArea + data_ov002_022cf16c.selectedIndex);
            data_ov002_022ce288.second_result++;
            return 0;
        } else {
            data_ov002_022ce288.second_result--;
            return 0;
        }
    case 2:
        pc_swap_list_owner(self);
        return 1;
    }
    return 0;
}

#include "adapter.h"
GX_RECORDS(func_ov002_02240f88, 1)
