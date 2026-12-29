/* Ov002_AiRepliesWithSolemnJudgment: C-39f stride-reuse. Bound 0x9c4 =
 * 0x868+0x15c. self stays in r0 (field->ip). */
typedef unsigned short u16;
struct S { u16 f0; u16 bit0:1; u16 rest:15; };
extern char gOv002_Duel[];
extern int Ov002_AiShouldCounterOpposingThreat(struct S *self, void *arg1);
extern int Ov002_AiHasNoOwnSummonEvent(struct S *self);
int Ov002_AiRepliesWithSolemnJudgment(struct S *self, void *arg1) {
    int v = *(int *)(gOv002_Duel + (self->bit0 & 1) * 0x868);
    if (v > 0x9c4) return 0;
    if (arg1 != 0) return Ov002_AiShouldCounterOpposingThreat(self, arg1);
    return Ov002_AiHasNoOwnSummonEvent(self);
}

#include "tests.h"

int test_Ov002_AiRepliesWithSolemnJudgment(PcAiCard *card, PcAiCard *other)
{
    return Ov002_AiRepliesWithSolemnJudgment((void *)card, other);
}
