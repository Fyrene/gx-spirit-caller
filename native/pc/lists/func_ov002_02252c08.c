#include "game/ov002_duel.h"

extern unsigned int Card_GetType(int id);
extern unsigned int Card_GetLevel(int id);
extern void Ov002_AddToCardList(int player, int kind, int idx);

void Ov002_ListCardsForGraveDragonsUpToLevelThree(int player, int unused1, int unused2) {
    (void)unused1;
    (void)unused2;
    int b0 = player & 1;
    unsigned int idx = 0;
    unsigned int cnt = gOv002_Duel.players[b0].graveCount;
    if (cnt > idx) {
        Ov002CardWord *row = gOv002_Duel.players[b0].grave;
        Ov002Player *base = &gOv002_Duel.players[b0];
        do {
            int id = row->id;
            if (Card_GetType(id) == 1 && (int)Card_GetLevel(id) <= 3) {
                Ov002_AddToCardList(player, 14, idx);
            }
            idx++;
            row++;
        } while (idx < base->graveCount);
    }
}
