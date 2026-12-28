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
    if (!duel->selectionActive)
        return 0;
    int kind = duel->selectionKind;
    int past_hand = area == 11 && index >= duel->players[player & 1].handCount;
    /* 02259124 never passes the preceding record on a pile query,
     * a missing hand entry or the other player's hand. */
    if (kind == 5 && !(area >= 12 && area <= 15) && !past_hand &&
        (area != 11 || duel->selectionPlayer == player)) {
        int depth = data_ov002_022ce288.depth;
        if (depth < 0 || depth > 16) {
            fputs("Invalid response chain depth\n", stderr);
            abort();
        }
        /* EUR 022ce588 + (depth - 1) * 24. Depth zero selects the
         * final primary record in the same contiguous array. */
        context.previous = (ReactionCard *)&data_ov002_022ce288.entries[31 + depth];
    }
    if (duel->selectionFilter) {
        if ((kind == 7 || kind == 9) && !past_hand)
            context.filter = pc_battle_target_filter(kind, duel->selectionFilter);
#ifdef GX_DIRECT
        if ((kind == 8 || kind == 10) && (int)(area + index) <= 10) {
            context.source = pc_list_owner();
            context.slot_filter = pc_slot_filter(duel->selectionFilter);
        }
#endif
    }
    return pc_zone_actions(player, area, index, &context);
}
