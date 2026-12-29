#include "target.h"
#include "game/ov002_duel.h"

int Ov002_AiPickHandCardByScore(int side, TargetFilter filter, int (*score)(int, int)) {
    unsigned int i;
    int result;
    int max;

    result = -1;
    max = 0;
    i = 0;

    if (i < gOv002_Duel.players[side & 1].handCount) {
        do {
            if (filter(side, 0xb, i)) {
                int value = score(side, i);
                if (value > max) {
                    max = value;
                    result = i;
                }
            }
            i++;
        } while (i < gOv002_Duel.players[side & 1].handCount);
    }
    return result;
}
