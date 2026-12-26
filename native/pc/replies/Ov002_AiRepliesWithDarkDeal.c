#include "../../../src/overlay002/Ov002_AiRepliesWithDarkDeal.c"

#include "tests.h"

int test_Ov002_AiRepliesWithDarkDeal(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiRepliesWithDarkDeal((void *)card);
}
