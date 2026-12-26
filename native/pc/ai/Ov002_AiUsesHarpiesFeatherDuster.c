#include "../../../src/overlay002/Ov002_AiUsesHarpiesFeatherDuster.c"

#include "tests.h"

int test_Ov002_AiUsesHarpiesFeatherDuster(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiUsesHarpiesFeatherDuster((void *)card);
}
