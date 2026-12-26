#include "../../../src/overlay002/Ov002_AiUsesHHeatedHeart.c"

#include "tests.h"

int test_Ov002_AiUsesHHeatedHeart(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiUsesHHeatedHeart((void *)card);
}
