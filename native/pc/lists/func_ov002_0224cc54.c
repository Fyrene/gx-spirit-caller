/* Ov002_ListCardsForOpponentDeckTop: opponent variant of Ov002_ListCardsForOwnDeckTop — guard and
 * post against the other player (1 - player). */
#include "ov002_core.h"
void Ov002_ListCardsForOpponentDeckTop(int player, int unused1, int unused2) {
    (void)unused1;
    (void)unused2;
    int opp = 1 - player;
    if (*(int *)((char *)gOv002_Duel_DeckCount + (opp & 1) * 0x868) == 0)
        return;
    Ov002_AddToCardList(opp, 13, 0);
}
