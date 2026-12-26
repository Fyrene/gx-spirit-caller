#include "../../../src/overlay002/Ov002_AiRepliesWithChainDestruction.c"

#include "tests.h"

int test_Ov002_AiRepliesWithChainDestruction(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiRepliesWithChainDestruction((void *)card);
}
