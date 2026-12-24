#include "duel.h"
#include <stdio.h>
#include <stdlib.h>

/* 021b1d48. The sentinel at index 0 is not a free list entry. */
int func_ov002_021b1d48(int player)
{
    (void)player;
    Ov002Duel *duel = &data_ov002_022cf16c;
    for (unsigned i = 1; i < sizeof duel->nodes / sizeof duel->nodes[0]; ++i)
        if (!duel->nodes[i].kind)
            return i;
    fputs("Duel node pool exhausted\n", stderr);
    abort();
}
