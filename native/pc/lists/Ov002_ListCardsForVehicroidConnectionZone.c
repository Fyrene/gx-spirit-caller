#include "game/ov002_duel.h"

extern int Card_IsVehicroid(int a0);
extern int Ov002_IsSummonTypeAndAttributeAllowed(int arg0, int arg1);
extern int Ov002_CanFuseFromHandOrField(int arg0, int arg1);
extern void Ov002_AddToCardList(int player, int kind, int idx);
void Ov002_ListCardsForVehicroidConnectionZone(int player, int unused1, int unused2) {
    (void)unused1;
    (void)unused2;
    unsigned i;
    Ov002CardWord *p;
    i = 0;
    if (i < gOv002_Duel.players[player & 1].extraCount) {
        p = gOv002_Duel.players[player & 1].extra;
        do {
            int id = p->id;
            if (Card_IsVehicroid(id) != 0 &&
                Ov002_IsSummonTypeAndAttributeAllowed(player, id) != 0 &&
                Ov002_CanFuseFromHandOrField(player, id) != 0)
                Ov002_AddToCardList(player, 12, i);
            i++;
            p++;
        } while (i < gOv002_Duel.players[player & 1].extraCount);
    }
}
