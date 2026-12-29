#include "game/ov002_duel_bytes.h"
/* Ov002_ListCardsForNormalHandMonsters: kind-11 post gated by Card_IsNormalMonster of the idx card. */
#include "ov002_core.h"
extern int Card_IsNormalMonster(int a);
void Ov002_ListCardsForNormalHandMonsters(int player, int arg1, int idx) {
    (void)arg1;
    int id = ((Ov002CardWord *)((char *)gOv002_Duel + (player & 1) * 0x868 + idx * 4 + 288))->id;
    if (Card_IsNormalMonster(id) == 0)
        return;
    Ov002_AddToCardList(player, 11, idx);
}
