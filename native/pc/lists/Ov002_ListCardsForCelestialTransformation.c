#include "game/ov002_duel_bytes.h"
/* Ov002_ListCardsForCelestialTransformation: kind-11 post if the idx card maps nonzero, is type 17,
 * and Ov002_CanSpecialSummonCard holds. */
#include "ov002_core.h"
extern int Card_IsMonster(int a);
extern int Card_GetType(int a);
extern int Ov002_CanSpecialSummonCard(int player, int id);
void Ov002_ListCardsForCelestialTransformation(int player, int arg1, int idx) {
    (void)arg1;
    int id = ((Ov002CardWord *)((char *)gOv002_Duel + (player & 1) * 0x868 + idx * 4 + 288))->id;
    if (Card_IsMonster(id) == 0)
        return;
    if (Card_GetType(id) != 17)
        return;
    if (Ov002_CanSpecialSummonCard(player, id) == 0)
        return;
    Ov002_AddToCardList(player, 11, idx);
}
