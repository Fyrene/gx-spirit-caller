#include "game/ov002_duel.h"

extern int Card_IsElementalHero(int id);
extern int Ov002_IsSummonTypeAndAttributeAllowed(int arg0, int arg1);
extern int Ov002_CanRemoveFromGrave(int arg0, int arg1);
extern int Ov002_GetFieldOrGraveFusionAction(int player, int kind, int idx);
extern int Ov002_CanFuseFromFieldOrGrave(int a, int b);
extern void Ov002_AddToCardList(int player, int kind, int idx);

void Ov002_ListCardsForHeroFusionAndMaterials(int player, int unused, int mode)
{
    (void)unused;
    if (mode == 0) {
        u32 i = 0;
        if (i < gOv002_Duel.players[player & 1].extraCount) {
            Ov002CardWord *row = gOv002_Duel.players[player & 1].extra;
            do {
                int id = row->id;
                if (Card_IsElementalHero(id) != 0 && Ov002_IsSummonTypeAndAttributeAllowed(player, id) != 0 && Ov002_CanFuseFromFieldOrGrave(player, id) != 0) {
                    Ov002_AddToCardList(player, 12, i);
                }
                i++;
                row++;
            } while (i < gOv002_Duel.players[player & 1].extraCount);
        }
    } else {
        int k;
        for (k = 0; k <= 4; k++) {
            if (Ov002_GetFieldOrGraveFusionAction(player, k, 0) != 0)
                Ov002_AddToCardList(player, k, 0);
        }
        if (Ov002_CanRemoveFromGrave(player, player) != 0) {
            u32 j = 0;
            if (j < gOv002_Duel.players[player & 1].graveCount) {
                do {
                    if (Ov002_GetFieldOrGraveFusionAction(player, 14, j) != 0)
                        Ov002_AddToCardList(player, 14, j);
                    j++;
                } while (j < gOv002_Duel.players[player & 1].graveCount);
            }
        }
    }
}
