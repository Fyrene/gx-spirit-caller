#include "game/ov002_duel.h"

extern unsigned int Card_GetAttribute(int id);
extern int Card_IsMonster(int x);
extern int Ov002_CardHasAttribute(int a, int b);
extern void Ov002_AddToCardList(int player, int kind, int idx);
void Ov002_ListCardsForSameAttributeGraveMonsters(int player, int card, int unused2) {
    (void)unused2;
    int idx = 0;
    Ov002CardWord *row;
    Ov002Player *base;
    int side = player & 1;
    if (gOv002_Duel.players[side].graveCount <= (unsigned)idx) return;
    {
        base = &gOv002_Duel.players[side];
        row = gOv002_Duel.players[side].grave;
        do {
            unsigned int id = row->id;
            unsigned int attr;
            if (Card_IsMonster(id) != 0) {
                attr = Card_GetAttribute(card);
                if (Ov002_CardHasAttribute(id, attr) != 0) {
                Ov002_AddToCardList(player, 14, idx);
            }
            }
            idx++;
            row++;
        } while ((unsigned)idx < base->graveCount);
    }
}
