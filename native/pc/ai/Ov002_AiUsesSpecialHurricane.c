/* Ov002_AiUsesSpecialHurricane: family 2244716a — guard on Ov002_AiCanPayDiscard,
 * else tail-return Ov002_AiHasNoFittingOwnSlot.
 *
 *     push  {r3, r4, r5, lr}
 *     mov   r5, r0
 *     mov   r4, r1
 *     bl    Ov002_AiCanPayDiscard
 *     cmp   r0, #0x0
 *     moveq r0, #0x0
 *     popeq {r3, r4, r5, pc}     ; if (... == 0) return 0
 *     mov   r0, r5
 *     mov   r1, r4
 *     bl    Ov002_AiHasNoFittingOwnSlot  ; return Ov002_AiHasNoFittingOwnSlot(self, arg)
 *     pop   {r3, r4, r5, pc}
 */

#include "predicates.h"

int Ov002_AiUsesSpecialHurricane(void *self, int arg) {
    if (Ov002_AiCanPayDiscard(self, arg) == 0) return 0;
    return Ov002_AiHasNoFittingOwnSlot(self, arg);
}

#include "tests.h"

int test_Ov002_AiUsesSpecialHurricane(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiUsesSpecialHurricane((void *)card, 0);
}
