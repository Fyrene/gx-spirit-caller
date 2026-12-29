/* Ov002_AiAcceptsEquipOnStrongMonster: family 2ca3cefd — return 1 iff both
 * Ov002_AiAcceptsFieldDuplicate and Ov002_AiHasEquipTargetWith1300Attack are non-zero, else 0.
 * Inverted polarity (body inside the `if`, not early-return) so the two
 * "return 0" paths share one epilogue, forcing orig's `beq` + `popne`
 * shape instead of predicated `moveq/popeq`.
 *
 *     push  {r3, r4, r5, lr}
 *     mov   r5, r0
 *     mov   r4, r1
 *     bl    Ov002_AiAcceptsFieldDuplicate
 *     cmp   r0, #0x0
 *     beq   .L_zero
 *     mov   r0, r5
 *     mov   r1, r4
 *     bl    Ov002_AiHasEquipTargetWith1300Attack
 *     cmp   r0, #0x0
 *     movne r0, #0x1
 *     popne {r3, r4, r5, pc}
 *  .L_zero:
 *     mov   r0, #0x0
 *     pop   {r3, r4, r5, pc}
 */

#include "predicates.h"

int Ov002_AiAcceptsEquipOnStrongMonster(void *self, int arg) {
    if (Ov002_AiAcceptsFieldDuplicate(self, arg) != 0) {
        if (Ov002_AiHasEquipTargetWith1300Attack(self, arg) != 0) return 1;
    }
    return 0;
}

#include "tests.h"

int test_Ov002_AiAcceptsEquipOnStrongMonster(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiAcceptsEquipOnStrongMonster((void *)card, 0);
}
