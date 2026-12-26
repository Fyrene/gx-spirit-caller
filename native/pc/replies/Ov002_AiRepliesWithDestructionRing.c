#include "../../../src/overlay002/Ov002_AiRepliesWithDestructionRing.c"

#include "tests.h"

int test_Ov002_AiRepliesWithDestructionRing(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiRepliesWithDestructionRing((void *)card);
}
