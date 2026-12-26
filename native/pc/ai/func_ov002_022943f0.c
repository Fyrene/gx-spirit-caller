/* func_ov002_022943f0: family 2ca3cefd — return 1 iff both
 * func_ov002_02291160 and func_ov002_02294370 are non-zero, else 0.
 * Inverted polarity (body inside the `if`, not early-return) so the two
 * "return 0" paths share one epilogue, forcing orig's `beq` + `popne`
 * shape instead of predicated `moveq/popeq`.
 *
 *     push  {r3, r4, r5, lr}
 *     mov   r5, r0
 *     mov   r4, r1
 *     bl    func_ov002_02291160
 *     cmp   r0, #0x0
 *     beq   .L_zero
 *     mov   r0, r5
 *     mov   r1, r4
 *     bl    func_ov002_02294370
 *     cmp   r0, #0x0
 *     movne r0, #0x1
 *     popne {r3, r4, r5, pc}
 *  .L_zero:
 *     mov   r0, #0x0
 *     pop   {r3, r4, r5, pc}
 */

#include "predicates.h"

int func_ov002_022943f0(void *self, int arg) {
    if (func_ov002_02291160(self, arg) != 0) {
        if (func_ov002_02294370(self, arg) != 0) return 1;
    }
    return 0;
}

#include "tests.h"

int test_func_ov002_022943f0(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return func_ov002_022943f0((void *)card, 0);
}
