#include "game/ov002_duel.h"

typedef struct {
    unsigned short id;
    unsigned short side:1;
    unsigned short kind:5;
    unsigned short rest:10;
    unsigned short pad4:6;
    unsigned short value:9;
    unsigned short rest4:1;
} Card;

extern int Ov002_IsTrapMonster(int a0, int a1);
extern int Ov002_CanTargetSlot(Card *card, int side, int slot);
extern int Ov002_CanEffectDestroySlot(Card *card, int side, int slot, int check);
int Ov002_FitsSlotDestroyOtherFaceUpSpellTrap(Card *card, int side, int slot) {
    if (slot < 5) {
        if (Ov002_IsTrapMonster(side, slot) == 0) return 0;
    }
    if (gOv002_Duel.players[side & 1].slots[slot].card.id == 0) return 0;
    if (gOv002_Duel.players[side & 1].slots[slot].active == 0) return 0;
    if (Ov002_CanTargetSlot(card, side, slot) == 0) return 0;
    if ((gOv002_Duel.players[side & 1].slots[slot].card.index * 2 + gOv002_Duel.players[side & 1].slots[slot].card.player) == card->value) return 0;
    return Ov002_CanEffectDestroySlot(card, side, slot, 0) != 0;
}

#include "fits.h"

int fit_func_ov002_021ea1b4(void *card, int side, int slot)
{
    return Ov002_FitsSlotDestroyOtherFaceUpSpellTrap(card, side, slot);
}
