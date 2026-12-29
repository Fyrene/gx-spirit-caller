#include "game/ov002_duel.h"
extern int Card_IsSpirit(int id);

/* EUR 0226baf8. The reconstructed D016C pointer at d10 is the
 * 32-bit linkEnded field, so later fields need the typed duel view. */
int Ov002_FilterFengshengMirrorSpirit(int player, int area, int index) {
    Ov002Duel *duel = &gOv002_Duel;
    if (player == duel->requestPlayer || area != 11)
        return 0;
    int id = duel->players[player & 1].hand[index].id;
    return Card_IsSpirit(id) ? 0x800 : 0;
}
