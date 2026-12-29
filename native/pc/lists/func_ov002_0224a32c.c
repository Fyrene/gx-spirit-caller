#include "game/ov002_duel.h"

extern unsigned int Card_GetType(int id);
extern void Ov002_AddToCardList(int player, int area, int index);

void Ov002_ListCardsForFlaggedGraveSpells(int player, int unused1, int unused2) {
    (void)unused1;
    (void)unused2;
    u32 i = 0;
    Ov002CardWord *card;

    if (gOv002_Duel.players[player & 1].graveCount > i) {
        card = gOv002_Duel.players[player & 1].grave;
        do {
            if (Card_GetType(card->id) == 0x16 && card->opposingEffect && !card->fromEarlierTurn) {
                Ov002_AddToCardList(player, 14, i);
            }
            i++;
            card++;
        } while (i < gOv002_Duel.players[player & 1].graveCount);
    }
}
