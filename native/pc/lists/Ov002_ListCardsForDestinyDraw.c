#include "game/ov002_duel_bytes.h"
/* Ov002_ListCardsForDestinyDraw: kind-11 post if the idx card maps nonzero and
 * Card_IsDestinyHero holds. */
#include "ov002_core.h"
extern int Card_IsMonster(int a);
extern int Card_IsDestinyHero(int a);
void Ov002_ListCardsForDestinyDraw(int player, int arg1, int idx) {
    (void)arg1;
    int id = ((Ov002CardWord *)((char *)gOv002_Duel + (player & 1) * 0x868 + idx * 4 + 288))->id;
    if (Card_IsMonster(id) == 0)
        return;
    if (Card_IsDestinyHero(id) == 0)
        return;
    Ov002_AddToCardList(player, 11, idx);
}
