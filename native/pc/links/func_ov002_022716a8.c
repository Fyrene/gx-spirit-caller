#include "game/ov002_duel.h"
#include "game/ov002_selection.h"

int Ov002_FilterTheTrickyDiscard(int player, int kind, int idx) {
    Ov002Selection *cur = &gOv002_Selection;
    if (player == cur->player && kind == 0xb) {
        Ov002CardWord *s = gOv002_Duel.players[player & 1].hand;
        if (cur->index != s[idx].index * 2 + s[idx].player) {
            return 0x800;
        }
    }
    return 0;
}
