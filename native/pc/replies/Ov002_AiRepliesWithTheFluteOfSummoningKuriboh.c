/* Ov002_AiRepliesWithTheFluteOfSummoningKuriboh: C-39e simplest variant — helper1 takes only `self`
 * (no bit-extract). 52 B, 13 ARM insns.
 *
 * Orig shape:
 *
 *     push  {r3, r4, r5, lr}
 *     movs  r4, r1                    ; arg1 in r4, set flags
 *     mov   r5, r0                    ; self in r5
 *     moveq r0, #0
 *     popeq {r3, r4, r5, pc}          ; if arg1 == 0: return 0
 *     bl    Ov002_AiHasListableCards       ; helper1(self) — self already in r0
 *     cmp   r0, #0
 *     moveq r0, #0
 *     popeq {r3, r4, r5, pc}
 *     mov   r0, r5
 *     mov   r1, r4
 *     bl    Ov002_AiIsFirstTargetOrBroadThreat       ; helper2(self, arg1)
 *     pop   {r3, r4, r5, pc}
 *
 * Brief 235 C-39e simplest case. See `Ov002_AiCanRespondWithOwnTarget.c` for
 * the recipe rationale.
 */

struct Func0228b894Self {
    unsigned short pad0;
    unsigned short f2;
};

extern int Ov002_AiHasListableCards(void *, int);
extern int Ov002_AiIsFirstTargetOrBroadThreat(struct Func0228b894Self *self, void *arg);

int Ov002_AiRepliesWithTheFluteOfSummoningKuriboh(struct Func0228b894Self *self, void *arg1) {
    if (arg1 == 0) return 0;
    if (Ov002_AiHasListableCards(self, 0) == 0) return 0;
    return Ov002_AiIsFirstTargetOrBroadThreat(self, arg1);
}

#include "tests.h"

int test_Ov002_AiRepliesWithTheFluteOfSummoningKuriboh(PcAiCard *card, PcAiCard *other)
{
    return Ov002_AiRepliesWithTheFluteOfSummoningKuriboh((void *)card, other);
}
