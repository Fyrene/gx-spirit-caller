#include "game/ov002_duel.h"



extern int Card_IsDestinyHero(int a0);
extern unsigned int Card_GetLevel(int id);
extern int Ov002_GetHandCardLevel(int side, int index);
extern int Ov002_CanSpecialSummonCard(int arg0, int arg1);
extern void Ov002_AddToCardList(int player, int kind, int idx);
void Ov002_ListCardsForDestinySignal(int a, int unused1, int unused2) {
    (void)unused1;
    (void)unused2;
    u32 player = a & 1;
    u32 i = 0;
    int id;


    if (i < gOv002_Duel.players[player].handCount) {


        do {
            id = gOv002_Duel.players[player].hand[i].id;
            if (Card_IsDestinyHero(id) != 0 && Ov002_GetHandCardLevel(a, gOv002_Duel.players[player].hand[i].index * 2 + gOv002_Duel.players[player].hand[i].player) <= 4 && Ov002_CanSpecialSummonCard(a, id) != 0)
                Ov002_AddToCardList(a, 11, i);
            i++;

        } while (i < gOv002_Duel.players[player].handCount);
    }
    i = 0;
    if (i < gOv002_Duel.players[player].deckCount) {


        do {
            id = gOv002_Duel.players[player].deck[i].id;
            if (Card_IsDestinyHero(id) != 0 && (int)Card_GetLevel(id) <= 4 && Ov002_CanSpecialSummonCard(a, id) != 0)
                Ov002_AddToCardList(a, 13, i);
            i++;

        } while (i < gOv002_Duel.players[player].deckCount);
    }
}
