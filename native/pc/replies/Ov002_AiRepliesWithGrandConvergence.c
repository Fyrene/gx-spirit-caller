#include "../../../src/overlay002/Ov002_AiRepliesWithGrandConvergence.c"

#include "tests.h"

int test_Ov002_AiRepliesWithGrandConvergence(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiRepliesWithGrandConvergence((void *)card);
}
