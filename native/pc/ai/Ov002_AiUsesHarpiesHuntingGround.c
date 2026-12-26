#include "../../../src/overlay002/Ov002_AiUsesHarpiesHuntingGround.c"

#include "tests.h"

int test_Ov002_AiUsesHarpiesHuntingGround(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiUsesHarpiesHuntingGround((void *)card, 0);
}
