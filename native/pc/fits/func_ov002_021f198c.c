#include "game/ov002_duel.h"

int Ov002_FitsSlotSetCard(void *card, int b, int c)
{
    (void)card;
    Ov002Slot *e = gOv002_Duel.players[b & 1].slots;

    if (e[c].card.id == 0) {
        return 0;
    }
    return gOv002_Duel.players[b & 1].slots[c].active == 0;
}

#include "fits.h"

int fit_func_ov002_021f198c(void *card, int side, int slot)
{
    return Ov002_FitsSlotSetCard(card, side, slot);
}
