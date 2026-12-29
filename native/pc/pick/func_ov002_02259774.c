#include "game/ov002_duel.h"

extern void *Ov002_GetCardWord(int, int, int);
extern int Ov002_GetSlotCardId(int, int);

void Ov002_RecordSelectedAction(int player, int area, int index, int action)
{
    Ov002Duel *d = &gOv002_Duel;
    d->selectedPlayer = player;
    d->selectedArea = area;
    d->selectedIndex = index;
    d->selectedAction = action;
    d->selectionDone = 1;
    d->actionState = 0;
    const Ov002CardWord *card = Ov002_GetCardWord(player, area, index);
    d->selectedId = card->id;
    d->selectedCopy = card->player + card->index * 2;
    d->selectionKind = 0;
    if (area <= 4)
        d->selectedId = Ov002_GetSlotCardId(player, area + index);
}
