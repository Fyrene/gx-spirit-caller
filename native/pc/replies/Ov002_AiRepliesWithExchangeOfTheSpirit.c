#include "../../../src/overlay002/Ov002_AiRepliesWithExchangeOfTheSpirit.c"

#include "tests.h"

int test_Ov002_AiRepliesWithExchangeOfTheSpirit(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiRepliesWithExchangeOfTheSpirit((void *)card);
}
