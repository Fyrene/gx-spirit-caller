/* Ov002_AiUsesCard5178: family 2ca3cefd sibling of 022943f0 — same
 * inverted-polarity shape, second helper is Ov002_AiHasOwnEquipTarget.
 *
 *     push  {r3, r4, r5, lr}
 *     mov   r5, r0
 *     mov   r4, r1
 *     bl    Ov002_AiAcceptsFieldDuplicate
 *     cmp   r0, #0x0
 *     beq   .L_zero
 *     mov   r0, r5
 *     mov   r1, r4
 *     bl    Ov002_AiHasOwnEquipTarget
 *     cmp   r0, #0x0
 *     movne r0, #0x1
 *     popne {r3, r4, r5, pc}
 *  .L_zero:
 *     mov   r0, #0x0
 *     pop   {r3, r4, r5, pc}
 */

#include "predicates.h"

int Ov002_AiUsesCard5178(void *self, int arg) {
    if (Ov002_AiAcceptsFieldDuplicate(self, arg) != 0) {
        if (Ov002_AiHasOwnEquipTarget(self, arg) != 0) return 1;
    }
    return 0;
}

#include "tests.h"

int test_Ov002_AiUsesCard5178(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiUsesCard5178((void *)card, 0);
}
