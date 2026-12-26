/* func_ov002_022950b0: family 2ca3cefd sibling of 022943f0 — same
 * inverted-polarity shape, second helper is func_ov002_022943c4.
 *
 *     push  {r3, r4, r5, lr}
 *     mov   r5, r0
 *     mov   r4, r1
 *     bl    func_ov002_02291160
 *     cmp   r0, #0x0
 *     beq   .L_zero
 *     mov   r0, r5
 *     mov   r1, r4
 *     bl    func_ov002_022943c4
 *     cmp   r0, #0x0
 *     movne r0, #0x1
 *     popne {r3, r4, r5, pc}
 *  .L_zero:
 *     mov   r0, #0x0
 *     pop   {r3, r4, r5, pc}
 */

#include "predicates.h"

int func_ov002_022950b0(void *self, int arg) {
    if (func_ov002_02291160(self, arg) != 0) {
        if (func_ov002_022943c4(self, arg) != 0) return 1;
    }
    return 0;
}

#include "tests.h"

int test_func_ov002_022950b0(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return func_ov002_022950b0((void *)card, 0);
}
