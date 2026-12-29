#include "game/ov002_duel.h"

extern unsigned int Card_GetType(int id);
extern unsigned int Card_GetLevel(int id);
extern int Ov002_CanSpecialSummonFromGrave(int a, int b, int c);
extern void Ov002_AddToCardList(int player, int kind, int idx);

void Ov002_ListCardsForAgido(int player, int unused, int kind) {
    (void)unused;
    int i = 0;
    int b0 = player & 1;
    int id;
    Ov002CardWord *row;
    if (gOv002_Duel.players[b0].graveCount <= (unsigned)i) return;
    row = gOv002_Duel.players[b0].grave;
    do {
        id = row->id;
        if (Card_GetType(id) == 17 && Ov002_CanSpecialSummonFromGrave(player, player, i) != 0) {
            if (kind == ((int)Card_GetLevel(id) >= 6 ? 6 : (int)Card_GetLevel(id))) {
                Ov002_AddToCardList(player, 14, i);
            }
        }
        i++;
        row++;
    } while ((unsigned)i < gOv002_Duel.players[b0].graveCount);
}
