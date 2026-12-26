#include "game/ov002_duel.h"
extern void func_ov002_0227aee0(int a, int b, int *out);
extern void func_ov002_0227af30(int a, int b, int *out);

int func_ov002_02280b74(int a, int player, int skip, int attack, int defense) {
    int i;
    int max;
    const Ov002Slot *cursor;
    int buf[11];
    cursor = data_ov002_022cf16c.players[player & 1].slots;
    max = -1;
    for (i = 0; i < 5; i++, ++cursor) {
        if (i != skip && cursor->card.id != 0) {
            int v = 0;
            if (a == player)
                func_ov002_0227aee0(player, i, buf);
            else
                func_ov002_0227af30(player, i, buf);
            if (attack != 0) {
                v = buf[5];
                if (v < 0) v = 0;
            }
            if (defense != 0) {
                if (v <= buf[6]) v = buf[6];
            }
            if (v > max) max = v;
        }
    }
    return max;
}
