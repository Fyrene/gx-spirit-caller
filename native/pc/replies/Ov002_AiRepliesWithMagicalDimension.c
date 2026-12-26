#include "../../../src/overlay002/Ov002_AiRepliesWithMagicalDimension.c"

#include "tests.h"

int test_Ov002_AiRepliesWithMagicalDimension(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiRepliesWithMagicalDimension((void *)card);
}
