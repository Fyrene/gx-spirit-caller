/* Ov002_StartPayLifePointsAndMarkUse: C-42 — 2-arg + 2 helpers + return 1.
 *
 *   push {r3, r4, r5, lr}; mov r5, r0; mov r4, r1
 *   bl Ov002_StartPayLifePoints(self, arg)
 *   mov r0, r5; mov r1, r4
 *   bl Ov002_StartMarkOncePerTurn(self, arg)
 *   mov r0, #1; pop
 */

extern int Ov002_StartPayLifePoints(void *self);
extern int Ov002_StartMarkOncePerTurn(void *self, int arg);

int Ov002_StartPayLifePointsAndMarkUse(void *self, int arg) {
    Ov002_StartPayLifePoints(self);
    Ov002_StartMarkOncePerTurn(self, arg);
    return 1;
}

#include "adapter.h"
GX_CONTEXT_FLAG(Ov002_StartPayLifePointsAndMarkUse)
