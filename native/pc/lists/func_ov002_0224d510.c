#include "game/ov002_duel_bytes.h"
#include "ov002_core.h"

extern int gOv002_Duel_RemovedCounts[];
extern int Card_IsMonster(int id);
extern int Ov002_CanSpecialSummonFromRemoved(int a, int b, int c);
extern int Ov002_IsCardVisible(int a, int b, int c);

/* Ov002_ListCardsForVisibleRemovedSummons: scan player's 0x5d0 id-array (bounded by the
 * gOv002_Duel_RemovedCounts count); for each entry whose id passes
 * Card_IsMonster, then Ov002_CanSpecialSummonFromRemoved(player, player, i), then
 * Ov002_IsCardVisible(player, 15, i), fire
 * Ov002_AddToCardList(player, 15, i). */
void Ov002_ListCardsForVisibleRemovedSummons(int player, int unused1, int unused2) {
    (void)unused1;
    (void)unused2;
    unsigned int count =
        *(unsigned int *)((char *)gOv002_Duel_RemovedCounts + (player & 1) * 0x868);
    unsigned int i = 0;
    if (i < count) {
        Ov002CardWord *arr = (Ov002CardWord *)((char *)gOv002_Duel +
                                                       (player & 1) * 0x868 + 0x5d0);
        do {
            int id = arr[i].id;
            if (Card_IsMonster(id) != 0) {
                if (Ov002_CanSpecialSummonFromRemoved(player, player, i) != 0) {
                    if (Ov002_IsCardVisible(player, 15, i) != 0) {
                        Ov002_AddToCardList(player, 15, i);
                    }
                }
            }
            i++;
        } while (i < *(unsigned int *)(gOv002_Duel + (player & 1) * 0x868 + 0x1c));
    }
}
