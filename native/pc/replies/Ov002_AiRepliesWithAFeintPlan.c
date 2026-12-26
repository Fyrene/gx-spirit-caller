#include "../../../src/overlay002/Ov002_AiRepliesWithAFeintPlan.c"

#include "tests.h"

int test_Ov002_AiRepliesWithAFeintPlan(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiRepliesWithAFeintPlan((void *)card);
}
