#include "duel.h"
#include <stdio.h>
#include <stdlib.h>

/* 021b1d48. The sentinel at index 0 is not a free list entry. */
int Ov002_FindFreeEffectNode(int player)
{
    (void)player;
    Ov002Duel *duel = &gOv002_Duel;
    for (unsigned i = 1; i < sizeof duel->nodes / sizeof duel->nodes[0]; ++i)
        if (!duel->nodes[i].kind)
            return i;
    fputs("Duel node pool exhausted\n", stderr);
    abort();
}
