#include "game/ov002_duel_bytes.h"
#include "ov002_core.h"

extern int Card_GetType(int id);
extern int Ov002_IsSummonTypeAndAttributeAllowed(int player, int id);
extern int Ov002_CanFuseFromHandOrField(int player, int id);

/* Ov002_ListCardsForPowerBond: scan player's 0x3a0 id-array (bounded by the
 * gOv002_Duel_ExtraCount count); for each entry whose Card_GetType kind == 7
 * and passes the Ov002_IsSummonTypeAndAttributeAllowed / Ov002_CanFuseFromHandOrField gates, fire
 * Ov002_AddToCardList(player, 12, i). */
void Ov002_ListCardsForPowerBond(int player, int unused1, int unused2) {
    (void)unused1;
    (void)unused2;
    unsigned int count =
        *(unsigned int *)((char *)gOv002_Duel_ExtraCount + (player & 1) * 0x868);
    unsigned int i = 0;
    if (i < count) {
        Ov002CardWord *arr = (Ov002CardWord *)((char *)gOv002_Duel +
                                                       (player & 1) * 0x868 + 0x3a0);
        do {
            int id = arr[i].id;
            if (Card_GetType(id) == 7) {
                if (Ov002_IsSummonTypeAndAttributeAllowed(player, id) != 0) {
                    if (Ov002_CanFuseFromHandOrField(player, id) != 0) {
                        Ov002_AddToCardList(player, 12, i);
                    }
                }
            }
            i++;
        } while (i < *(unsigned int *)(gOv002_Duel + (player & 1) * 0x868 + 0x18));
    }
}
