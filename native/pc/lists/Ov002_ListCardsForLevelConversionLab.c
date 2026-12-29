#include "game/ov002_duel_bytes.h"
/* Ov002_ListCardsForLevelConversionLab: if the player's idx card maps (Card_IsMonster) to a
 * nonzero type, post a kind-11 entry to Ov002_AddToCardList. */
#include "ov002_core.h"
extern int Card_IsMonster(int a);
void Ov002_ListCardsForLevelConversionLab(int player, int arg1, int idx) {
    (void)arg1;
    int id = ((Ov002CardWord *)((char *)gOv002_Duel + (player & 1) * 0x868 + idx * 4 + 288))->id;
    if (Card_IsMonster(id) == 0)
        return;
    Ov002_AddToCardList(player, 11, idx);
}
