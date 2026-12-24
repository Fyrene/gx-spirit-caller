/* State writes of src/overlay002/func_ov002_02259774.c. */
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
