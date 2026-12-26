#include "../../../src/overlay002/Ov002_AiRepliesWithBlindDestruction.c"

#include "tests.h"

int test_Ov002_AiRepliesWithBlindDestruction(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiRepliesWithBlindDestruction((void *)card);
}
