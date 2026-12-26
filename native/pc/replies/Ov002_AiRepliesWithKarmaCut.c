#include "../../../src/overlay002/Ov002_AiRepliesWithKarmaCut.c"

#include "tests.h"

int test_Ov002_AiRepliesWithKarmaCut(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiRepliesWithKarmaCut((void *)card);
}
