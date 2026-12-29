/* State writes of src/overlay002/Ov002_RecordSelectedAction.c. */
#include "duel.h"

void pc_select_card(Ov002Duel *duel, int player, int area, int index,
                    int action, Ov002CardWord card, int effective_id)
{
    duel->selectedPlayer = player;
    duel->selectedArea = area;
    duel->selectedIndex = index;
    duel->selectedAction = action;
    duel->selectionDone = 1;
    duel->actionState = 0;
    duel->selectedId = area <= 4 ? effective_id : (int)card.id;
    duel->selectedCopy = card.player + 2 * card.index;
    duel->selectionKind = 0;
}

/* State 5 of the original draw phase. */
void pc_draw_selection(Ov002Duel *duel)
{
    if (duel->selectionDone) {
        if (duel->selectedAction == 12) {
            ++duel->stepState;
            return;
        }
        duel->actionRunning = 1;
    }
    --duel->stepState;
}
