#include "../../../src/overlay002/Ov002_AiUsesHystericParty.c"

#include "tests.h"

int test_Ov002_AiUsesHystericParty(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiUsesHystericParty((void *)card, 0);
}
