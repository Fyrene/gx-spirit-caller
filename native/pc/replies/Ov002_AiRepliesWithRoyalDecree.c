#include "../../../src/overlay002/Ov002_AiRepliesWithRoyalDecree.c"

#include "tests.h"

int test_Ov002_AiRepliesWithRoyalDecree(PcAiCard *card, PcAiCard *other)
{
    return Ov002_AiRepliesWithRoyalDecree((void *)card, (void *)other);
}
