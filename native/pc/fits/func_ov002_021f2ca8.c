#include "game/ov002_duel.h"

typedef struct {
    unsigned short f0;
    unsigned short flag0 : 1;
    unsigned short field : 5;
    unsigned short : 10;
    unsigned short : 6;
    unsigned short value : 9;
    unsigned short : 1;
} Card021c1e44;

extern int Ov002_IsSlotUnaffectedByEffect(Card021c1e44 *a0, int a1, int a2);
int Ov002_FitsSlotOtherOwnAffectedCard(Card021c1e44 *self, int player, int slot) {

    if (self->flag0 != player) return 0;

    if (gOv002_Duel.players[player & 1].slots[slot].card.id == 0) return 0;
    if (gOv002_Duel.players[player & 1].slots[slot].card.index * 2 + gOv002_Duel.players[player & 1].slots[slot].card.player == self->value) return 0;
    return Ov002_IsSlotUnaffectedByEffect(self, player, slot) == 0;
}

#include "fits.h"

int fit_func_ov002_021f2ca8(void *card, int side, int slot)
{
    return Ov002_FitsSlotOtherOwnAffectedCard(card, side, slot);
}
