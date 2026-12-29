#include "game/ov002_duel.h"

typedef struct { unsigned short id; unsigned short side:1; unsigned short rest:15; unsigned short pad[4]; unsigned short count; } Card;

extern int Ov002_CanTargetSlot(Card *card, int side, int slot);
extern int Ov002_GetSlotLevel(int player, int slot);
extern int Ov002_CountCounters1A90(int, int);
extern int Ov002_CanChangeControl(int side, int slot, int id);
extern int Ov002_CountListableCards(int player, int arg1, int arg2);
int Ov002_FitsSlotOpposingTargetByLevelOrCounter(Card *card, int side, int slot) {
    unsigned int i;
    if (slot >= 5) return 0;
    if (side == card->side) return 0;
    if (gOv002_Duel.players[side & 1].slots[slot].card.id == 0) return 0;
    if (gOv002_Duel.players[side & 1].slots[slot].active == 0) return 0;
    if (Ov002_CanTargetSlot(card, side, slot) == 0) return 0;
    switch (card->id) {
    case 0x17b0:
        return Ov002_GetSlotLevel(side, slot) > 1;
    case 0x192b:
        card->count = Ov002_GetSlotLevel(side, slot);
        i = 0;
        if (i < gOv002_Duel.players[card->side & 1].handCount) {
            do {
                if (Ov002_CountListableCards(card->side, card->id, i) != 0) return 1;
                i++;
            } while (i < gOv002_Duel.players[card->side & 1].handCount);
        }
        return 0;
    case 0x1a9c:
        if (Ov002_CountCounters1A90(side, slot) == 0) return 0;
        return Ov002_CanChangeControl(side, slot, card->id) != 0;
    }
    return 1;
}

#include "fits.h"

int fit_func_ov002_021f2478(void *card, int side, int slot)
{
    return Ov002_FitsSlotOpposingTargetByLevelOrCounter(card, side, slot);
}
