#include "../../../src/overlay002/Ov002_AiRepliesWithOrderToSmash.c"

#include "tests.h"

int test_Ov002_AiRepliesWithOrderToSmash(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiRepliesWithOrderToSmash((void *)card);
}
