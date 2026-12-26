#include "../../../src/overlay002/Ov002_AiRepliesWithKuriboh.c"

#include "tests.h"

int test_Ov002_AiRepliesWithKuriboh(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiRepliesWithKuriboh((void *)card);
}
