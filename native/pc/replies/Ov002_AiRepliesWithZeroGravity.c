#include "../../../src/overlay002/Ov002_AiRepliesWithZeroGravity.c"

#include "tests.h"

int test_Ov002_AiRepliesWithZeroGravity(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiRepliesWithZeroGravity((void *)card);
}
