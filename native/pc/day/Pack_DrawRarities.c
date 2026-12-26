/* Pack_DrawRarities: fill pack n's 2-bit rarity slots. Every block of ten slots
 * draws from a fresh set of weights, and so does the remainder. */
#include "day.h"

static inline void init_weights(int *weights) {
    unsigned int mode = gSave.looks;

    weights[0] = 7;
    weights[1] = 2;
    weights[2] = 1;
    mode = (mode & LOOKS_SPIRIT) >> LOOKS_SPIRIT_SHIFT;
    if (mode == 14) {
        switch (gSave.spiritStates[13].level) {
        case 0:
            weights[0] = 6;
            weights[1] = 3;
            weights[2] = 1;
            break;
        case 1:
            weights[0] = 6;
            weights[1] = 2;
            weights[2] = 2;
            break;
        case 2:
            weights[0] = 5;
            weights[1] = 3;
            weights[2] = 2;
            break;
        }
    }
}

void Pack_DrawRarities(int n) {
    SavedPack *e;
    int total, block, j, done, remain;
    int weights[3];
    int index, pos;

    if (n == 0) return;
    func_020a9950(gSharedState.frame);
    e = &gSave.packs[n - 1];
    if (e->stock > 64) {
        fputs("Saved pack stock exceeds rarity storage\n", stderr);
        abort();
    }
    pos = 0;
    e->rarities[3] = 0;
    e->rarities[2] = 0;
    e->rarities[1] = 0;
    e->rarities[0] = 0;
    total = e->stock / 10;
    for (block = 0; block < total; block++) {
        init_weights(weights);
        for (j = 0; j < 10; j++) {
            done = 0;
            while (!done) {
                index = func_020a991c() % 3;
                if (weights[index] > 0) {
                    e->rarities[pos / 16] |= (u32)(index + 1) << ((pos % 16) * 2);
                    weights[index]--;
                    done = 1;
                }
            }
            pos++;
        }
    }
    remain = e->stock - total * 10;
    init_weights(weights);
    for (j = 0; j < remain; j++) {
        done = 0;
        while (!done) {
            index = func_020a991c() % 3;
            if (weights[index] > 0) {
                e->rarities[pos / 16] |= (u32)(index + 1) << ((pos % 16) * 2);
                weights[index]--;
                done = 1;
            }
        }
        pos++;
    }
}
