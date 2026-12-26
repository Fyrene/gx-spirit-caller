#ifdef GX_DIRECT
#include "battle/target.h"
#include "links/slot_selection.h"
#include "list_owner.h"
#else
#include "target_filter.h"
#define pc_battle_target_filter pc_target_filter
#endif
#include "main_phase.h"
#include "chain.h"
#include <stdio.h>
#include <stdlib.h>

extern LegacyEvents data_ov002_022ce288;
extern int data_ov002_022cd73c[];
int func_ov002_02259420(int player, int area, unsigned index)
{
    Ov002Duel *duel = &data_ov002_022cf16c;
    ZoneContext context = {.local=data_ov002_022cd73c[1]};
    if (duel->selectionActive && duel->selectionKind == 5) {
        int count = data_ov002_022ce288.depth;
        if (count < 1 || count > 16) {
            fputs("Invalid response chain depth\n", stderr);
            abort();
        }
        context.previous = (ReactionCard *)&data_ov002_022ce288.entries[32 + count - 1];
    }
    if (duel->selectionActive && duel->selectionKind >= 7 && duel->selectionFilter) {
#ifdef GX_DIRECT
        if (duel->selectionKind == 8 || duel->selectionKind == 10) {
            context.source = pc_list_owner();
            context.slot_filter = pc_slot_filter(duel->selectionFilter);
        } else
#endif
            context.filter = pc_battle_target_filter(duel->selectionKind, duel->selectionFilter);
    }
    return pc_zone_actions(player, area, index, &context);
}
