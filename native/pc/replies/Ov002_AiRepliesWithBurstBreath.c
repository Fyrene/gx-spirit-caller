#include "../../../src/overlay002/Ov002_AiRepliesWithBurstBreath.c"

#include "tests.h"

int test_Ov002_AiRepliesWithBurstBreath(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiRepliesWithBurstBreath((void *)card);
}
