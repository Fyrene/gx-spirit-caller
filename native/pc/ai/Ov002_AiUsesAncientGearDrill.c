/* Ov002_AiUsesAncientGearDrill: family 2244716a sibling of Ov002_AiUsesSpecialHurricane — same
 * shape, tail helper is func_ov002_02291214.
 *
 *     push  {r3, r4, r5, lr}
 *     mov   r5, r0
 *     mov   r4, r1
 *     bl    func_ov002_02291248
 *     cmp   r0, #0x0
 *     moveq r0, #0x0
 *     popeq {r3, r4, r5, pc}     ; if (... == 0) return 0
 *     mov   r0, r5
 *     mov   r1, r4
 *     bl    func_ov002_02291214  ; return func_ov002_02291214(self, arg)
 *     pop   {r3, r4, r5, pc}
 */

#include "predicates.h"

int Ov002_AiUsesAncientGearDrill(void *self, int arg) {
    if (func_ov002_02291248(self, arg) == 0) return 0;
    return func_ov002_02291214(self, arg);
}

#include "tests.h"

int test_Ov002_AiUsesAncientGearDrill(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiUsesAncientGearDrill((void *)card, 0);
}
