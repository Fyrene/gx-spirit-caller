#include "../../../src/overlay002/Ov002_AiRepliesWithRingOfDestruction.c"

#include "tests.h"

int test_Ov002_AiRepliesWithRingOfDestruction(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiRepliesWithRingOfDestruction((void *)card);
}
