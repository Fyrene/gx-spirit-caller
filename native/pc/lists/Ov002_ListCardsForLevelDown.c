#include "game/ov002_duel.h"

extern unsigned int Card_GetLevel(int id);
extern int Card_GetLvFamily(int id);
extern int Card_IsMonster(int x);
extern int Ov002_IsSummonTypeAndAttributeAllowed(int arg0, int arg1);
extern int Ov002_PassesRevivalMarkCheck(Ov002CardWord *p);
extern void Ov002_AddToCardList(int player, int kind, int idx);
void Ov002_ListCardsForLevelDown(int player, int arg1, int packedArg) {
    (void)arg1;
    unsigned int packed = packedArg;
    int other = (unsigned short)(packed >> 16);
    int id = (unsigned short)packed;
    int level = (int)Card_GetLevel(id);
    int type = Card_GetLvFamily(id);
    unsigned int idx = 0;
    unsigned int cnt = gOv002_Duel.players[other & 1].graveCount;
    if (cnt > idx) {
        int card;
        Ov002CardWord *row = gOv002_Duel.players[other & 1].grave;
        Ov002CardWord *own = gOv002_Duel.players[player & 1].grave;
        Ov002Player *base = &gOv002_Duel.players[other & 1];
        do {
            card = row->id;
            if (Card_IsMonster(card) != 0 && (int)Card_GetLevel(card) < level && type == Card_GetLvFamily(card) && Ov002_IsSummonTypeAndAttributeAllowed(player, card) != 0 && Ov002_PassesRevivalMarkCheck(own) != 0)
                Ov002_AddToCardList(other, 14, idx);
            idx++;
            row++;
            own++;
        } while (idx < base->graveCount);
    }
}
