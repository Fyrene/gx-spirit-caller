#include "../../../src/overlay002/Ov002_AiRepliesWithSuperRejuvenation.c"

#include "tests.h"

int test_Ov002_AiRepliesWithSuperRejuvenation(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiRepliesWithSuperRejuvenation((void *)card);
}
