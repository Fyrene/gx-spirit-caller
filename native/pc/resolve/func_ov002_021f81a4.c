/* Ov002_StartMarkMonsterOrChooseEffect: route arg0 by slot kind (bits 5..9 of +2) — <=4 to the
 * default handler (021f4a4c), else the special one (021f5824); arg1 passed through. */
#include "../../../src/overlay002/ov002_core.h"
extern int Ov002_StartChooseEffectAndPayCost(void *a, void *b);
extern int Ov002_StartMarkOncePerTurn(void *a, int b);
int Ov002_StartMarkMonsterOrChooseEffect(void *arg0, void *arg1) {
    if ((((unsigned)*(u16 *)((char *)arg0 + 2)) << 26 >> 27) <= 4)
        return Ov002_StartMarkOncePerTurn(arg0, arg1 != 0);
    return Ov002_StartChooseEffectAndPayCost(arg0, arg1);
}

#include "adapter.h"
GX_RECORDS(Ov002_StartMarkMonsterOrChooseEffect, 0)
