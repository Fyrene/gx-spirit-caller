#include "game/ov002_duel.h"

extern int Card_IsLvMonster(int id);
extern int Card_ListNamedSummonTargets(int id, int *out);
extern int Ov002_FindInDeckById(int player, int arg1);
extern int Ov002_FindInHandById(int player, int arg1);

int Ov002_AiFindLevelUpCard(int player, int idx) {
    int out[2];
    int id = gOv002_Duel.players[player & 1].slots[idx].card.id;
    int last;
    if (Card_IsLvMonster(id) != 0) {
        /* 0x1823 and 0x1906 are LV monsters with no successor. */
        int count = Card_ListNamedSummonTargets(id, out);
        if (!count) return 0;
        last = count - 1;
        if (id < out[last]) {
            if (Ov002_FindInHandById(player, out[last]) >= 0 || Ov002_FindInDeckById(player, out[last]) >= 0)
                return out[last];
        }
    }
    return 0;
}
