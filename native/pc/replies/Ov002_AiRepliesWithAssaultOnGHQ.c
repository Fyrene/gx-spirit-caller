#include "../../../src/overlay002/Ov002_AiRepliesWithAssaultOnGHQ.c"

#include "tests.h"

int test_Ov002_AiRepliesWithAssaultOnGHQ(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiRepliesWithAssaultOnGHQ((void *)card);
}
