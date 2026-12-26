#include "game/ov002_duel.h"

int func_ov002_021f198c(void *card, int b, int c)
{
    (void)card;
    Ov002Slot *e = data_ov002_022cf16c.players[b & 1].slots;

    if (e[c].card.id == 0) {
        return 0;
    }
    return data_ov002_022cf16c.players[b & 1].slots[c].active == 0;
}

#include "fits.h"

int fit_func_ov002_021f198c(void *card, int side, int slot)
{
    return func_ov002_021f198c(card, side, slot);
}
