#include "summon.h"
#include "game/ov002_duel.h"

#include "attack/stats.h"

int Ov002_AiFindWeakestMonster(int a, int b, int c, int d, int e) {
    Ov002CardStats buf;
    int i;
    int bestv = 99999;
    Ov002Slot *row = gOv002_Duel.players[b & 1].slots;
    int v;
    int best = -1;
    for (i = 0; i < 5; i++, row++) {
        if (i != c && row->card.id != 0) {
            v = 0;
            if (a == b) {
                Ov002_ComputeFaceUpCardStats(b, i, &buf);
            } else {
                Ov002_AiEstimateCardStats(b, i, &buf);
            }
            if (d) {
                v = buf.attack;
                if (v < 0)
                    v = 0;
            }
            if (e) {
                if (v <= buf.defense)
                    v = buf.defense;
            }
            if (v < bestv) {
                best = i;
                bestv = v;
            }
        }
    }
    return best;
}
