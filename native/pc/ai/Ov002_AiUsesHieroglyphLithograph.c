#include "../../../src/overlay002/Ov002_AiUsesHieroglyphLithograph.c"

#include "tests.h"

int test_Ov002_AiUsesHieroglyphLithograph(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiUsesHieroglyphLithograph((void *)card);
}
