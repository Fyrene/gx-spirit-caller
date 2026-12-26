#include "game/ov002_duel.h"

extern int Ov002_IsHandOpen(int a0);
extern unsigned int Ov002_Random(unsigned int x);
extern void Ov002_CopyCardWord(Ov002CardWord *dst, const Ov002CardWord *src);

int func_ov002_021c3d84(int player) {
    Ov002CardWord temp;
    int i;
    Ov002CardWord *last;
    Ov002CardWord *pick;
    if (Ov002_IsHandOpen(player) != 0)
        return 0;
    i = data_ov002_022cf16c.players[player & 1].handCount;
    if (i == 0)
        return 0;
    i--;
    if (i > 0) {
        last = &data_ov002_022cf16c.players[player & 1].hand[i];
        do {
            pick = &data_ov002_022cf16c.players[player & 1].hand[Ov002_Random(i + 1)];
            Ov002_CopyCardWord(&temp, pick);
            Ov002_CopyCardWord(pick, last);
            Ov002_CopyCardWord(last, &temp);
            i--;
            last--;
        } while (i > 0);
    }
    return 1;
}
