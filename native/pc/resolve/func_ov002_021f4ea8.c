/* Ov002_StartOptionalSelfTribute: C-42 — 2-arg, helper1(self,arg) ≠ 1 → return n, else helper2.
 *
 *   push {r3, r4, r5, lr}; mov r5, r0; mov r4, r1
 *   bl Ov002_StartOptionalActivation(self, arg)
 *   cmp r0, #1; popne
 *   mov r0, r5; mov r1, r4
 *   bl Ov002_StartTributeSelf(self, arg)
 *   pop
 */

extern int Ov002_StartOptionalActivation(void *self, void *arg);
extern int Ov002_StartTributeSelf(void *self, int arg);

int Ov002_StartOptionalSelfTribute(void *self, void *arg) {
    int n = Ov002_StartOptionalActivation(self, arg);
    if (n != 1) return n;
    return Ov002_StartTributeSelf(self, arg != 0);
}

#include "adapter.h"
GX_RECORDS(Ov002_StartOptionalSelfTribute, 0)
