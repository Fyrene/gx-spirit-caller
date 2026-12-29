/* Ov002_ChooseFieldTargetForOptionOne: switch-on-ldrh dispatch.
 *
 *     push  {r3, lr}
 *     ldrh  r2, [r0, #12]
 *     cmp   r2, #1
 *     beq   .case1
 *     cmp   r2, #2
 *     beq   .case2
 *     b     .default
 *   .case1: bl helper; pop
 *   .case2: mov r0, #1; pop
 *   .default: mov r0, #1; pop
 *
 * Recipe: gotcha 7 — 2-arg function makes
 * r1 live for the helper call, forcing the switch temp to r2.
 */
struct FuncOv00202241bc4Self { char pad[12]; unsigned short f12; };

extern int Ov002_ChooseFieldTarget(struct FuncOv00202241bc4Self *self, void *arg);

int Ov002_ChooseFieldTargetForOptionOne(struct FuncOv00202241bc4Self *self, void *arg) {
    switch (self->f12) {
    case 1: return Ov002_ChooseFieldTarget(self, arg);
    case 2: return 1;
    default: return 1;
    }
}

#include "adapter.h"
GX_RECORDS(Ov002_ChooseFieldTargetForOptionOne, 0)
