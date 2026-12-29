/* Ov002_StartMarkUseAndPayDiscardCost: family 3 — 2 helpers + bool tail.
 *
 *     push {r3, r4, r5, lr}
 *     mov r5, r0; mov r4, r1
 *     bl Ov002_StartMarkOncePerTurn(self, arg)
 *     cmp r0, #0; moveq r0, #0; popeq    ; predicated early-return on 0
 *     mov r0, r5; mov r1, r4
 *     bl Ov002_StartDiscardCost(self, arg)
 *     cmp r0, #0; movne r0, #1; moveq r0, #0    ; bool tail
 *     pop
 *
 * Sibling family: 4 picks (021fa5e8, 02203df4, Ov002_CanActivateMonsterRelief, 0220a7b8).
 */
extern int Ov002_StartMarkOncePerTurn(void *self, int arg);
extern int Ov002_StartDiscardCost(void *self, int arg);

int Ov002_StartMarkUseAndPayDiscardCost(void *self, int arg) {
    if (Ov002_StartMarkOncePerTurn(self, arg) == 0) return 0;
    return Ov002_StartDiscardCost(self, arg) != 0;
}

#include "adapter.h"
GX_CONTEXT_FLAG(Ov002_StartMarkUseAndPayDiscardCost)
