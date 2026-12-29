/* Ov002_StartDarkMagicCurtain: C-42 — 2-helper sequence with same args.
 *
 *   push {r3, r4, r5, lr}
 *   mov r5, r0; mov r4, r1
 *   bl helper1(self, arg1)
 *   mov r0, r5; mov r1, r4
 *   bl helper2(self, arg1)
 *   pop
 */

extern int Ov002_StartAddPlayerEffectForCopy(void *self);
extern int Ov002_StartPayLifePoints(void *self);

int Ov002_StartDarkMagicCurtain(void *self) {
    Ov002_StartAddPlayerEffectForCopy(self);
    return Ov002_StartPayLifePoints(self);
}

#include "adapter.h"
GX_TRIGGER(Ov002_StartDarkMagicCurtain)
