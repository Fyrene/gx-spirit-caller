#include "game/ov002_duel.h"

extern int Card_IsMonster(int x);
extern int Card_IsGravekeeper(int x);
extern int Ov002_CanSpecialSummonFromGrave(int player, int side, int index);
extern void Ov002_AddToCardList(int player, int kind, int idx);

void Ov002_ListCardsForGravekeeperRevival(int player, int unused1, int unused2)
{
    (void)unused1;
    (void)unused2;
    unsigned int i = 0;
    Ov002CardWord *slot;
    if (gOv002_Duel.players[player & 1].graveCount <= i) return;
    slot = gOv002_Duel.players[player & 1].grave;
    do {
        int id = slot->id;
        if (Card_IsMonster(id) != 0 && Card_IsGravekeeper(id) != 0 && Ov002_CanSpecialSummonFromGrave(player, player, i) != 0)
            Ov002_AddToCardList(player, 14, i);
        i++;
        slot++;
    } while (i < gOv002_Duel.players[player & 1].graveCount);
}
