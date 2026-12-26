#include "effects.h"

int pc_count_slots(void *card, PcFit *test, int side, int first, int last, int skip_blocked)
{
    int count = 0;
    for (int i = first; i <= last; ++i) {
        if (skip_blocked && (data_ov002_022cf16c.players[side & 1].slots[i].flags & 4)) continue;
        if (test(card, side, i)) ++count;
    }
    return count;
}

unsigned func_ov002_02257750(void *card, PcFit *test)
{
    unsigned mask = 0;
    for (int side = 0; side < 2; ++side) {
        for (int i = 0; i <= 10; ++i) {
            if (!(data_ov002_022cf16c.players[side].slots[i].flags & 4) && test(card, side, i))
                mask |= 1u << (i + side * 16);
        }
    }
    return mask;
}
