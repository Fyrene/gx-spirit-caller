#include "../../../src/overlay002/Ov002_AiRepliesWithTimeSeal.c"

#include "tests.h"

int test_Ov002_AiRepliesWithTimeSeal(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiRepliesWithTimeSeal((void *)card);
}
