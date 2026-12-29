#include "game/ov002_duel.h"

extern unsigned int Card_GetType(int id);
extern unsigned int Card_GetLevel(int id);
extern int Card_IsMonster(int x);
extern int Ov002_CanSpecialSummonCard(int arg0, int arg1);
extern void Ov002_AddToCardList(int player, int kind, int idx);

void Ov002_ListCardsForApprenticeMagician(int player, int unused1, int unused2) {
    (void)unused1;
    (void)unused2;
    u32 i;
    int side = player & 1;
    i = 0;
    if (gOv002_Duel.players[side].deckCount <= i) return;
    {
        Ov002CardWord *p;
        p = gOv002_Duel.players[side].deck;
        do {
            int id = p->id;
            if (Card_IsMonster(id) && (int)Card_GetLevel(id) <= 2 && Card_GetType(id) == 0x12 && Ov002_CanSpecialSummonCard(player, id))
                Ov002_AddToCardList(player, 13, i);
            i++;
            p++;
        } while (i < gOv002_Duel.players[side].deckCount);
    }
}
