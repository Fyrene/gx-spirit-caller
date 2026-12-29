#include "game/ov002_duel_bytes.h"
/* Ov002_ListCardsForRitualForegone: kind-11 post if Card_IsRitualMonster of the idx card holds and
 * Ov002_IsSummonTypeAndAttributeAllowed holds. */
#include "ov002_core.h"
extern int Card_IsRitualMonster(int a);
extern int Ov002_IsSummonTypeAndAttributeAllowed(int player, int id);
void Ov002_ListCardsForRitualForegone(int player, int arg1, int idx) {
    (void)arg1;
    int id = ((Ov002CardWord *)((char *)gOv002_Duel + (player & 1) * 0x868 + idx * 4 + 288))->id;
    if (Card_IsRitualMonster(id) == 0)
        return;
    if (Ov002_IsSummonTypeAndAttributeAllowed(player, id) == 0)
        return;
    Ov002_AddToCardList(player, 11, idx);
}
