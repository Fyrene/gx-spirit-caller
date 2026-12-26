#include "../../../src/overlay002/Ov002_AiRepliesWithGraverobbersRetribution.c"

#include "tests.h"

int test_Ov002_AiRepliesWithGraverobbersRetribution(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiRepliesWithGraverobbersRetribution((void *)card);
}
